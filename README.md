pour compiler:
```x86_64-w64-mingw32-gcc ./client/main.c -o main.exe -lws2_32 -lole32 -loleaut32 -luuid -ltaskschd -mwindows```
(le -mwindows cache la fenetre du .exe)

démarrer le listener:
```nc -lvnp 7777```


pour debug sur vm:
# Débogage d'un programme Windows (C / API Win32) depuis Ubuntu

Compilation sur Ubuntu avec MinGW, exécution et débogage sur une VM Windows
(Proxmox) via `gdbserver` + `gdb`, piloté depuis VS Code.

```
┌────────────── Ubuntu ──────────────┐        ┌──────── VM Windows (Proxmox) ───────┐
│  VS Code (F5)                       │        │                                     │
│   ├─ x86_64-w64-mingw32-gcc  (build)│        │  OpenSSH Server  (reçoit le .exe)   │
│   ├─ scp  (deploy) ─────────────────┼── SSH ─┼─▶ C:\Users\test\dev\prog.exe         │
│   └─ x86_64-w64-mingw32-gdb ────────┼─ 1234 ─┼─▶ gdbserver.exe (exécute + debug)   │
└─────────────────────────────────────┘        └─────────────────────────────────────┘
```

## Valeurs à adapter

| Variable           | Valeur dans ce guide          |
| ------------------ | ----------------------------- |
| IP de la VM        | `192.168.1.36`                |
| Utilisateur Windows| `test` (**administrateur**)    |
| Dossier de dépôt   | `C:\Users\test\dev`            |
| Port gdbserver     | `1234`                        |

---

## Partie A — VM Windows sur Proxmox

1. **ISO** : téléverser l'ISO Windows 11 + télécharger l'ISO VirtIO :
   `https://fedorapeople.org/groups/virt/virtio-win/direct-downloads/stable-virtio/virtio-win.iso`
2. **Create VM** :
   - OS : ISO Windows + cocher « Add additional drive for VirtIO drivers » (virtio-win)
   - System : Machine `q35`, BIOS `OVMF (UEFI)`, EFI disk, **TPM v2.0**, Qemu Agent
   - Disks : bus SCSI, 64 Go — CPU : type `host`, 4 cœurs — RAM : 8192 Mo
   - Network : bridge `vmbr0`, modèle VirtIO
3. **Installer Windows** : au choix du disque → « Charger un pilote » → `vioscsi\w11\amd64`,
   puis `NetKVM\w11\amd64` pour le réseau. Créer l'utilisateur `test`.
4. **Finaliser** : lancer `virtio-win-guest-tools.exe` depuis le CD virtio.
   **Activer Internet** et **fixer l'IP** (réservation DHCP ou IP statique).

---

## Partie B — Configuration Windows (dans la VM)

### B.1 — Serveur SSH, pare-feu, dossier (PowerShell **admin**)

```powershell
# Serveur SSH
Add-WindowsCapability -Online -Name OpenSSH.Server~~~~0.0.1.0
Start-Service sshd
Set-Service -Name sshd -StartupType Automatic

# Pare-feu : ports SSH (22) et gdbserver (1234)
New-NetFirewallRule -DisplayName "SSH"       -Direction Inbound -Protocol TCP -LocalPort 22   -Action Allow
New-NetFirewallRule -DisplayName "gdbserver" -Direction Inbound -Protocol TCP -LocalPort 1234 -Action Allow

# Dossier de dépôt du .exe
mkdir C:\Users\test\dev
```

> Si `Add-WindowsCapability` échoue avec `0x80240438`, c'est que la VM n'a pas
> accès à Internet / Windows Update. Vérifier la connexion et réessayer.

### B.2 — gdbserver via MSYS2

1. Installer **MSYS2** : https://www.msys2.org/ (dossier `C:\msys64`).
2. Ouvrir **« MSYS2 UCRT64 »** (menu Démarrer) et taper les commandes **au clavier**
   (le copier-coller dans la console Proxmox insère des caractères parasites) :
   ```bash
   pacman -Syu          # si demande de fermer, rouvrir et relancer
   pacman -S mingw-w64-ucrt-x86_64-gdb
   ```
   > En cas de `could not lock database: File exists` : fermer les autres fenêtres
   > MSYS2 puis `rm -f /var/lib/pacman/db.lck` et recommencer.
3. Vérifier : le fichier `C:\msys64\ucrt64\bin\gdbserver.exe` doit exister.

> ⚠️ **`pacman` et `ls` → fenêtre MSYS2.** `Get-Service`, `New-NetFirewallRule`,
> `netstat` → PowerShell. Ce sont deux terminaux différents.

---

## Partie C — Configuration Ubuntu

### C.1 — Compilateur + debugger Windows

```bash
sudo apt update
sudo apt install mingw-w64 gdb-mingw-w64
```

Donne `x86_64-w64-mingw32-gcc` (compilateur) et `x86_64-w64-mingw32-gdb` (debugger).

### C.2 — SSH sans mot de passe

```bash
# Créer la clé (Entrée à chaque question) et l'afficher
ssh-keygen -t ed25519
cat ~/.ssh/id_ed25519.pub   # copier la ligne 'ssh-ed25519 ...'
```

Dans la VM (PowerShell **admin**), coller la clé. Comme `test` est administrateur,
Windows lit les clés dans un fichier **spécial** (pas `~\.ssh`) :

```powershell
Add-Content -Path C:\ProgramData\ssh\administrators_authorized_keys -Value "ssh-ed25519 AAAA...LA_CLE... user@ubuntu"
icacls C:\ProgramData\ssh\administrators_authorized_keys /inheritance:r /grant "*S-1-5-32-544:F" /grant "*S-1-5-18:F"
```

Raccourci côté Ubuntu — `~/.ssh/config` :

```
Host win
    HostName 192.168.1.36
    User test
```

Test : `ssh win` doit ouvrir `C:\Users\test>` **sans mot de passe**.
(Ne pas tester avec `ping` : Windows le bloque par défaut.)

---

## Partie D — Configuration VS Code

Projet : le dossier ouvert est la **racine** ; le code est dans `client/`.
Extension requise : **C/C++** (`ms-vscode.cpptools`).

### `.vscode/c_cpp_properties.json`

```json
{
  "configurations": [{
    "name": "MinGW Windows",
    "compilerPath": "/usr/bin/x86_64-w64-mingw32-gcc",
    "intelliSenseMode": "windows-gcc-x64",
    "cStandard": "c17",
    "includePath": ["${workspaceFolder}/**"]
  }],
  "version": 4
}
```

### `.vscode/tasks.json`

```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build",
      "type": "shell",
      "command": "mkdir -p client/build && x86_64-w64-mingw32-gcc -g -O0 -static -Wall client/main.c -o client/build/prog.exe -lws2_32",
      "problemMatcher": ["$gcc"],
      "group": { "kind": "build", "isDefault": true }
    },
    {
      "label": "deploy",
      "type": "shell",
      "command": "ssh win 'taskkill /F /IM gdbserver.exe /IM prog.exe' >/dev/null 2>&1; scp client/build/prog.exe win:dev/prog.exe",
      "dependsOn": "build",
      "problemMatcher": []
    },
    {
      "label": "gdbserver",
      "type": "shell",
      "command": "ssh -n win 'C:\\msys64\\ucrt64\\bin\\gdbserver.exe 0.0.0.0:1234 C:\\Users\\test\\dev\\prog.exe'",
      "dependsOn": "deploy",
      "isBackground": true,
      "problemMatcher": {
        "pattern": { "regexp": "^(.*)$", "file": 1, "location": 1, "message": 1 },
        "background": {
          "activeOnStart": true,
          "beginsPattern": ".",
          "endsPattern": "Listening on port"
        }
      }
    }
  ]
}
```

### `.vscode/launch.json`

```json
{
  "version": "0.2.0",
  "configurations": [{
    "name": "Debug sur VM Windows",
    "type": "cppdbg",
    "request": "launch",
    "program": "${workspaceFolder}/client/build/prog.exe",
    "cwd": "${workspaceFolder}",
    "MIMode": "gdb",
    "miDebuggerPath": "/usr/bin/x86_64-w64-mingw32-gdb",
    "miDebuggerServerAddress": "192.168.1.36:1234",
    "stopAtEntry": true,
    "preLaunchTask": "gdbserver",
    "setupCommands": [
      { "text": "-enable-pretty-printing", "ignoreFailures": true }
    ]
  }]
}
```

---

## Utilisation quotidienne

1. Poser un breakpoint (clic dans la marge).
2. **F5** → build → copie dans la VM → gdbserver → connexion → arrêt sur `main`.
3. Si le dialogue *« Error exists after running preLaunchTask »* apparaît :
   cocher **« Remember my choice »** + **« Debug Anyway »** (inoffensif : ce sont
   les lignes de sortie de gdbserver prises pour des erreurs).

Navigation : **F10** ligne suivante · **F11** entrer · **Shift+F11** sortir ·
**F5** continuer · **Shift+F5** arrêter. Les `printf` arrivent dans l'onglet
**Terminal** de la tâche « gdbserver ».

### Exécuter sans débogueur

```bash
x86_64-w64-mingw32-gcc -O2 -static client/main.c -o client/build/prog.exe -lws2_32 \
  && scp client/build/prog.exe win:dev/prog.exe \
  && ssh win 'C:\Users\test\dev\prog.exe'
```

### Options de compilation

| Option        | Rôle                                             |
| ------------- | ------------------------------------------------ |
| `-g -O0`      | infos de debug, pas d'optimisation (**debug**)   |
| `-static`     | embarque les dépendances → pas de DLL manquante  |
| `-lws2_32`    | sockets Winsock                                  |
| `-mwindows`   | **masque la console** → à mettre pour la version finale, à retirer pour le debug (sinon pas de `printf`) |

---

## Dépannage (pièges rencontrés)

| Symptôme | Cause / Solution |
| --- | --- |
| `ssh win` tourne dans le vide | Mauvaise IP, service `sshd` arrêté, ou pare-feu. `Get-Service sshd` doit être `Running`. |
| `ssh` demande un mot de passe | Clé mal posée, ou `icacls` non exécuté. Vérifier `administrators_authorized_keys`. |
| gdb : **Connection timed out** | Port 1234 bloqué (pare-feu Windows **ou** Proxmox), **ou** gdbserver en IPv6 seul. |
| `netstat -an \| findstr 1234` montre `[::]:1234` | gdbserver écoute en **IPv6 uniquement** → lancer `gdbserver 0.0.0.0:1234 ...` pour forcer l'IPv4. |
| `nc -zv IP 1234` bloque alors que le port est ouvert | gdbserver **ne tourne pas** : port autorisé mais sans listener → Windows jette le paquet (pas de « refused »). |
| `scp` : Permission denied | Le `.exe` est verrouillé car encore en cours d'exécution → `ssh win taskkill /F /IM prog.exe`. |
| `pacman` : command not found | Lancé dans PowerShell au lieu de la fenêtre **MSYS2**. |
| `undefined reference to ...` | Bibliothèque manquante : ajouter le `-l...` correspondant (la doc MSDN indique la DLL). |

### Vérifier le pare-feu Proxmox

VM → **Firewall** → **Options** : si `Firewall = No`, Proxmox ne filtre rien
(les « Input/Output Policy: DROP » ne s'appliquent pas). S'il est activé, ajouter
les ports 22, 1234 (et 3389 pour RDP).

---

## Astuces

- **RDP** (Remmina) plutôt que la console Proxmox : copier-coller fiable, plus fluide.
  Windows → Paramètres → Système → Bureau à distance → Activer.
- **Snapshot Proxmox** une fois tout configuré (VM → Snapshots → Take Snapshot)
  pour revenir à un état propre en un clic.
- `OutputDebugStringA()` + **DebugView** (Sysinternals) pour tracer sans console.

# si erreur reponse vide:
```
ssh win "taskkill /F /IM gdbserver.exe /IM prog.exe"
ssh win "netstat -ano | findstr 1234"
```
# voir si le terminal est admin
`([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)`

# pour compiler le service revserse shell
`bash buildall.sh`

# a lancer avant de debug
`ssh -N -o ExitOnForwardFailure=yes -L 127.0.0.1:1234:127.0.0.1:1234 win`