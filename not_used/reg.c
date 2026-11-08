#define COBJMACROS
#include <winsock2.h>
#include <winreg.h>

void addValueToRegistry(HKEY hkValue, LPCSTR *subKeyName, LPCSTR *valueName, LPCSTR *data){
    HKEY hKey;

    RegOpenKeyExA(hkValue, subKeyName, 0, KEY_WRITE, &hKey); // TODO: mettre HKEY_LOCAL_MACHINE si admin
    RegSetValueExA(hKey, valueName, 0, REG_SZ, data, strlen(data)+1);
    
    RegCloseKey(hKey);
}