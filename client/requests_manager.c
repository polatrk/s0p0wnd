#include <curl/curl.h>
#include <cJSON.h>

char* registerMachineUrl = "http://192.168.56.1:8888/machine";

// int registerMachine(){
//     CURL *curl;
//     CURLcode result;

//     curl = curl_easy_init();
//     if(curl == NULL){
//         return EXIT_FAILURE;
//     }
    
//     curl_easy_setopt(curl, CURLOPT_URL, registerMachineUrl);

//     result = curl_easy_perform(curl);
//     if(result != CURLE_OK) {
//         return EXIT_FAILURE;
//     }

//     curl_easy_cleanup(curl);

//     return EXIT_SUCCESS;
// }

int registerMachine()
{
    cJSON *root = NULL;
    char *json = NULL;
    CURL *curl = NULL;
    CURLcode res = CURLE_FAILED_INIT;
    struct curl_slist *headers = NULL;


    root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "state", TRUE);
    cJSON_AddStringToObject(root, "ip", "1.1.1.1");

    json = cJSON_PrintUnformatted(root);

    curl = curl_easy_init();
    if(curl == NULL){
        goto cleanup;
    }

    headers = curl_slist_append(headers, "Expect:");
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, -1L);

    curl_easy_setopt(curl, CURLOPT_URL, registerMachineUrl);

    res = curl_easy_perform(curl);
    if(res != CURLE_OK) {
        goto cleanup;
    }

    cleanup:
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    cJSON_Delete(root);
    free(json);
    return EXIT_FAILURE;
}