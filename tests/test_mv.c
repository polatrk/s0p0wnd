#include <winsock2.h>
#include <stdio.h>
#include <winreg.h>
#pragma comment(lib,"ws2_32")

char *destFileLocation;

int main(int argc, char** argv)
{
    char currentFilePath[PATH_MAX];
    destFileLocation = "C:/Users/lab/Contacts/contacts.exe";

    getcwd(currentFilePath, sizeof(currentFilePath));

    printf("1\n");
    printf(currentFilePath);
    printf("\n");

    strcat(currentFilePath, "/");
    printf("2\n");
    printf(currentFilePath);
    printf("\n");

    strcat(currentFilePath, argv[0]);
    printf("3\n");
    printf(currentFilePath);
    printf("\n");

    printf(argv[0]);

    int res = rename(argv[0], destFileLocation);
    system("pause");
    return 0;
}