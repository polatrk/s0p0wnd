#include <winsock2.h>
#include <stdio.h>
#include <winreg.h>
#pragma comment(lib,"ws2_32")


TOKEN_ELEVATION_TYPE elevationType = TokenElevationTypeDefault;



int main(int argc, char** argv)
{
    setProcessElevationType();
    if (elevationType == TokenElevationTypeDefault) {
        printf("default");
    }    
    if (elevationType == TokenElevationTypeLimited) {
        printf("limited");
    }    
    if (elevationType == TokenElevationTypeFull) {
        printf("full");
    }
    system("pause");
}

void setProcessElevationType(){
    HANDLE hProcToken;

    OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hProcToken);
    DWORD returnLenght = 0;
    GetTokenInformation(hProcToken, TokenElevationType, &elevationType, sizeof(elevationType), &returnLenght);
}