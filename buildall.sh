x86_64-w64-mingw32-gcc ./client/svc_reverse_shell.c -o rev.exe -mconsole -ladvapi32 -lws2_32
x86_64-w64-mingw32-gcc ./client/main.c -o main.exe -lws2_32 -lole32 -loleaut32 -luuid -ltaskschd -mwindows