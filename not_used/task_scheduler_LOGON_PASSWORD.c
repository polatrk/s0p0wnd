#define COBJMACROS
#define _WIN32_DCOM
#define INITGUID

#include <windows.h>
#include <stdio.h>
// #include <comdef.h>
//  Include the task header file.
#include <taskschd.h>
#pragma comment(lib, "taskschd.lib")
#pragma comment(lib, "comsupp.lib")

void createTask(wchar_t* destFileLocation){
    // init com
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if(FAILED(hr)) {
        printf("\nCoInitializeEx failed: %x", hr);
        return EXIT_FAILURE;
    }

    // set general com security level
    hr = CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_PKT_PRIVACY, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, 0, NULL);
    if(FAILED(hr)){
        printf("\nfailed to set general com security level: %x", hr);
        CoUninitialize();
        return EXIT_FAILURE;
    }
    
    // create task service instance
    ITaskService* pService = NULL;
    hr = CoCreateInstance(&CLSID_TaskScheduler, NULL, CLSCTX_INPROC_SERVER, &IID_ITaskService, (void**)&pService);
    if(FAILED(hr)){
        printf("\nfailed to create task service instance: %x", hr);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // connect to task service
    VARIANT vEmpty;
    VariantInit(&vEmpty);
    hr = ITaskService_Connect(pService, vEmpty, vEmpty, vEmpty, vEmpty);
    if(FAILED(hr)){
        printf("\n failed to connect to task service : %x", hr);
        ITaskService_Release(pService);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // take to pointer to the root task folder that will hold the new task
    ITaskFolder* pRootFolder = NULL;
    BSTR bRoot = SysAllocString(L"\\");
    hr = ITaskService_GetFolder(pService, bRoot, &pRootFolder);
    if(FAILED(hr)){
        printf("\n failed to take to pointer to the root task folder that will hold the new task : %x", hr);
        ITaskService_Release(pService);
        CoUninitialize();
        return EXIT_FAILURE;
    }
    SysFreeString(bRoot);

    // delete existing task TODO: skip task creation if already existing
    BSTR bTaskName = SysAllocString(L"AARev");
    // ITaskFolder_DeleteTask(pRootFolder, bTaskName, 0);

    // create new task
    ITaskDefinition* pTask = NULL;
    hr = ITaskService_NewTask(pService, 0, &pTask);
    ITaskService_Release(pService);
    if(FAILED(hr)){
        printf("\n failed to create new task : %x", hr);
        ITaskFolder_Release(pRootFolder);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // get the registration info from the task for setting the identification
    IRegistrationInfo* pRegInfo = NULL;
    hr = ITaskDefinition_get_RegistrationInfo(pTask, &pRegInfo);
    if(FAILED(hr)){
        printf("\n failed to get the registration info from the task for setting the identification : %x", hr);
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return EXIT_FAILURE;
    }
    
    hr = IRegistrationInfo_put_Author(pRegInfo, L"Author Name");
    IRegistrationInfo_Release(pRegInfo);
    if(FAILED(hr)){
        printf("\n failed to put identification ifnos : %x", hr);
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // create the principal for the task (to have the highest privileges)
    IPrincipal* pPrincipal = NULL; 
    hr = ITaskDefinition_get_Principal(pTask, &pPrincipal);
    if(FAILED(hr)){
        printf("\n failed to create thje principal : %x", hr);
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // define how thr principal get the privileges
    hr = IPrincipal_put_LogonType(pPrincipal, TASK_LOGON_PASSWORD);
    if(FAILED(hr))
        printf("\n failed to put principal's logon type : %x", hr);

    // define user
    hr = IPrincipal_put_UserId(pPrincipal, SysAllocString(L"win11-lab-viro\\lab"));
    if(FAILED(hr))
        printf("\n failed to put principal's logon type : %x", hr);

    // set run level to the highest possible
    hr = IPrincipal_put_RunLevel(pPrincipal, TASK_RUNLEVEL_HIGHEST);
    IPrincipal_Release(pPrincipal);
    if(FAILED(hr)){
        printf("\n failed to set run level : %x", hr);
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return EXIT_FAILURE;
    }

    // create the settings for the task
    ITaskSettings* pSettings = NULL;
    hr = ITaskDefinition_get_Settings(pTask, &pSettings);
    if(FAILED(hr)){
        printf("\nfailed to get settings pointer: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }

    // setting value for the task
    hr = ITaskSettings_put_StartWhenAvailable(pSettings, VARIANT_TRUE);
    if(FAILED(hr)){
        printf("\nfailed to put settings infos: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }
    ITaskSettings_Release(pSettings);

    // get the trigger collection to insert logon trigger
    ITriggerCollection* pTriggerCollection = NULL;
    hr = ITaskDefinition_get_Triggers(pTask, &pTriggerCollection);
    if(FAILED(hr)){
        printf("\nfailed get trigger collection: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }

    // add booot trigger to the taskl
    ITrigger* pTrigger = NULL;
    hr = ITriggerCollection_Create(pTriggerCollection, TASK_TRIGGER_BOOT, &pTrigger);
    if(FAILED(hr)){
        printf("\nfailed get trigger collection: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }
    ITriggerCollection_Release(pTriggerCollection);

    // ILogonTrigger* pLogonTrigger = NULL;
    // hr = ITrigger_QueryInterface(pTrigger, &IID_ILogonTrigger, (void**)pLogonTrigger);
    // if(FAILED(hr)){
    //     printf("\nfailed to query ILogonTrigger: %x", hr );
    //     ITaskFolder_Release(pRootFolder);
    //     ITaskDefinition_Release(pTask);
    //     CoUninitialize();
    //     return 1;
    // }
    ITrigger_Release(pTrigger);

    // get action collection
    IActionCollection* pActionCollection = NULL;
    hr = ITaskDefinition_get_Actions(pTask, &pActionCollection);
    if(FAILED(hr)){
        printf("\nfailed get action collection: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }

    // create the action with executable option
    IAction* pAction = NULL;
    hr = IActionCollection_Create(pActionCollection, TASK_ACTION_EXEC, &pAction);
    IActionCollection_Release(pActionCollection);
    if(FAILED(hr)){
        printf("\nfailed create the action: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }

    // get exec action ptr
    IExecAction* pExecAction = NULL;
    hr = IAction_QueryInterface(pAction, &IID_IExecAction, (void**)&pExecAction);
    IAction_Release(pAction);
    if(FAILED(hr)){
        printf("\nfailed to qery IExecAction: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }

    // put exec path
    BSTR bExecActionPahth = SysAllocString(destFileLocation);
    hr = IExecAction_put_Path(pExecAction, bExecActionPahth);
    IExecAction_Release(pExecAction);
    if(FAILED(hr)){
        printf("\nfailed to put exec path: %x", hr );
        ITaskFolder_Release(pRootFolder);
        ITaskDefinition_Release(pTask);
        CoUninitialize();
        return 1;
    }
    SysFreeString(bExecActionPahth);


    VARIANT varPrincipal;
    VariantInit(&varPrincipal);
    varPrincipal.vt = VT_BSTR;
    varPrincipal.bstrVal =
        SysAllocString(L"win11-lab-viro\\lab");

    VARIANT varPassword;
    VariantInit(&varPassword);
    varPassword.vt = VT_BSTR;
    varPassword.bstrVal = SysAllocString(L"lab");

    VARIANT varSddl;
    VariantInit(&varSddl);

    IRegisteredTask* pRegisteredTask = NULL;
    hr = ITaskFolder_RegisterTaskDefinition(
        pRootFolder,
        bTaskName,
        pTask,
        TASK_CREATE_OR_UPDATE,
        varPrincipal,
        varPassword,
        TASK_LOGON_PASSWORD,
        varSddl,
        (void**)&pRegisteredTask
    );
    if(FAILED(hr)){
        printf("\n failed to register task definition : %x", hr);
        return EXIT_FAILURE;
    }
    
    SysFreeString(bTaskName);
    VariantClear(&varPrincipal);
    VariantClear(&varPassword);
    VariantClear(&varSddl);
    
    if(pRegisteredTask != NULL)
        IRegisteredTask_Release(pRegisteredTask);
    ITaskFolder_Release(pRootFolder);
    ITaskDefinition_Release(pTask);
    CoUninitialize();

    return EXIT_SUCCESS;
}