#include <curl/curl.h>
#include <cJSON.h>

// char* registerMachineUrl = "http://192.168.56.1:8888/machine";

// // int registerMachine(){
// //     CURL *curl;
// //     CURLcode result;

// //     curl = curl_easy_init();
// //     if(curl == NULL){
// //         return EXIT_FAILURE;
// //     }
    
// //     curl_easy_setopt(curl, CURLOPT_URL, registerMachineUrl);

// //     result = curl_easy_perform(curl);
// //     if(result != CURLE_OK) {
// //         return EXIT_FAILURE;
// //     }

// //     curl_easy_cleanup(curl);

// //     return EXIT_SUCCESS;
// // }

// int main()
// {
//     cJSON *root = NULL;
//     char *json = NULL;
//     CURL *curl = NULL;
//     CURLcode res = CURLE_FAILED_INIT;
//     struct curl_slist *headers = NULL;


//     root = cJSON_CreateObject();
//     cJSON_AddStringToObject(root, "state", TRUE);
//     cJSON_AddStringToObject(root, "ip", "1.1.1.1");

//     json = cJSON_PrintUnformatted(root);

//     curl = curl_easy_init();
//     if(curl == NULL){
//         goto cleanup;
//     }

//     headers = curl_slist_append(headers, "Expect:");
//     headers = curl_slist_append(headers, "Content-Type: application/json");
//     curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

//     curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json);
//     curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, -1L);

//     curl_easy_setopt(curl, CURLOPT_URL, registerMachineUrl);

//     res = curl_easy_perform(curl);
//     if(res != CURLE_OK) {
//         goto cleanup;
//     }

//     cleanup:
//     curl_slist_free_all(headers);
//     curl_easy_cleanup(curl);
//     cJSON_Delete(root);
//     free(json);
//     return EXIT_FAILURE;
// }

int PostJSON()
{
  int retcode = FALSE;
  cJSON *root = NULL;
  char *json = NULL;
  CURL *curl = NULL;
  CURLcode res = CURLE_FAILED_INIT;
  char errbuf[CURL_ERROR_SIZE] = { 0, };
  struct curl_slist *headers = NULL;
  char agent[1024] = { 0, };

    printf("a");

  root = cJSON_CreateObject();
  if(!root) {
    printf(stderr, "Error: cJSON_CreateObject failed.\n");
    goto cleanup;
  }
    printf("b");

  if(!cJSON_AddStringToObject(root, "state", TRUE)) {
    printf(stderr, "Error: cJSON_AddStringToObject failed.\n");
    goto cleanup;
  }  
    printf("c");

  if(!cJSON_AddStringToObject(root, "ip", "1.1.1.1")) {
    printf(stderr, "Error: cJSON_AddStringToObject failed.\n");
    goto cleanup;
  }
    printf("d");

  json = cJSON_PrintUnformatted(root);
  if(!json) {
    printf(stderr, "Error: cJSON_PrintUnformatted failed.\n");
    goto cleanup;
  }

  curl = curl_easy_init();
  if(!curl) {
    printf(stderr, "Error: curl_easy_init failed.\n");
    goto cleanup;
  }

  /* CURLOPT_CAINFO
     To verify SSL sites you may need to load a bundle of certificates.
     You can download the default bundle here:
     https://raw.githubusercontent.com/bagder/ca-bundle/master/ca-bundle.crt
     However your SSL backend might use a database in addition to or instead of
     the bundle.
     https://curl.haxx.se/docs/ssl-compared.html
     */
  curl_easy_setopt(curl, CURLOPT_CAINFO, "curl-ca-bundle.crt");

  snprintf(agent, sizeof(agent), "libcurl/%s",
           curl_version_info(CURLVERSION_NOW)->version);
  agent[sizeof(agent) - 1] = 0;
  curl_easy_setopt(curl, CURLOPT_USERAGENT, agent);

  headers = curl_slist_append(headers, "Expect:");
  headers = curl_slist_append(headers, "Content-Type: application/json");
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json);
  curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, -1L);

  /* This is a test server, it fakes a reply as if the json object were
     created */
  curl_easy_setopt(curl, CURLOPT_URL,
                   "http://jsonplaceholder.typicode.com/posts");

  curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
  curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);

  res = curl_easy_perform(curl);
  if(res != CURLE_OK) {
    size_t len = strlen(errbuf);
    printf(stderr, "\nlibcurl: (%d) ", res);
    if(len)
      printf(stderr, "%s%s", errbuf, ((errbuf[len - 1] != '\n') ? "\n" : ""));
    printf(stderr, "%s\n\n", curl_easy_strerror(res));
    goto cleanup;
  }

  retcode = TRUE;
cleanup:
  printf("faiuled");
  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);
  cJSON_Delete(root);
  free(json);
  return retcode;
}

int main(int argc, char *argv[])
{
    printf("1");
//   if(argc != 3) {
//     printf(stderr, "Usage: PostJSON <name> <value>\n");
//     return EXIT_FAILURE;
//   }

  if(curl_global_init(CURL_GLOBAL_ALL)) {
    printf(stderr, "Fatal: The initialization of libcurl has failed.\n");
    return EXIT_FAILURE;
  }
    printf("2");

  if(atexit(curl_global_cleanup)) {
    printf(stderr, "Fatal: atexit failed to register curl_global_cleanup.\n");
    curl_global_cleanup();
    return EXIT_FAILURE;
  }
    printf("3");

  if(!PostJSON(argv[1], argv[2])) {
    printf(stderr, "Fatal: PostJSON failed.\n");
    return EXIT_FAILURE;
  }
    printf("4");

  return EXIT_SUCCESS;
}
