#include <curl/curl.h>
#include <cJSON.h>
#include "uuid4.c"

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


    UUID4_STATE_T state;
    UUID4_T uuid;

    uuid4_seed(&state);
    uuid4_gen(&state, &uuid);

    char uuidBuffer[UUID4_STR_BUFFER_SIZE];
    if (!uuid4_to_s(uuid, uuidBuffer, sizeof(uuidBuffer)))
        return EXIT_FAILURE;

    root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "state", "conected");
    cJSON_AddStringToObject(root, "uuid", uuidBuffer);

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
}