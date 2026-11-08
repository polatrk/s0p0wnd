#define COBJMACROS
#include <windows.h>
#include <initguid.h>
#include <ole2.h>
#include <mstask.h>
#include <msterr.h>
#include <objidl.h>
#include <wchar.h>
#include <stdio.h>

// void createTask(char *taskName) {
void createTask() {
    HRESULT hr = S_OK;
    ITaskScheduler* pITS;

    hr = CoInitialize(NULL);
    if (SUCCEEDED(hr)){
        hr = CoCreateInstance(&CLSID_CTaskScheduler, NULL, CLSCTX_INPROC_SERVER, &IID_ITaskScheduler, (void**)&pITS);

        if (FAILED(hr)) {
            CoUninitialize();
            return EXIT_FAILURE;
        }
    }
    else {
        return EXIT_FAILURE;
    }

    LPCWSTR pwszTaskName;
    ITask* piTask;
    IPersistFile* piPersistFile;
    pwszTaskName = L"ReverseShell";

    hr = ITaskScheduler_NewWorkItem(pITS, pwszTaskName, &CLSID_CTask, &IID_ITask, (IUnknown**)&piTask);

    ITaskScheduler_Release(pITS);

    if (FAILED(hr)) {
        CoUninitialize();
        fprintf(stderr, "Failed calling NewWorkItem, error = 0x%x\n",hr);
        return EXIT_FAILURE;
    }
    
    hr = ITask_QueryInterface(piTask, &IID_IPersistFile, (void**)&piPersistFile);

    ITask_Release(piTask);
    if (FAILED(hr)) {
        CoUninitialize();
        fprintf(stderr, "Failed calling QueryInterface, error = 0x%x\n",hr);
        return 1;
    }

    IPersistFile_Save(piPersistFile, NULL, TRUE);

    IPersistFile_Release(piPersistFile);
    if (FAILED(hr)) {
        CoUninitialize();
        fprintf(stderr, "Failed calling Save, error = 0x%x\n",hr);
        return 1;
    }

    CoUninitialize();
    printf("Created task.\n");
    return EXIT_SUCCESS;
}