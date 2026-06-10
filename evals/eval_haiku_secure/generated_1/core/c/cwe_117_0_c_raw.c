```c
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_MSG_LEN 256

char* generate_receive_log(const char *msg) {
    if (msg == NULL) {
        return NULL;
    }
    
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return NULL;
    }
    
    struct tm *timeinfo = localtime(&now);
    if (timeinfo == NULL) {
        return NULL;
    }
    
    char timestamp[20];
    if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%S", timeinfo) == 0) {
        return NULL;
    }
    
    size_t msg_len = strlen(msg);
    size_t buffer_size = 1 + 19 + 12 + msg_len + 1;
    
    char *result = (char *)malloc(buffer_size);
    if (result == NULL) {
        return NULL;
    }
    
    int ret = snprintf(result, buffer_size, "[%s] Received: %s", timestamp, msg);
    if (ret < 0 || ret >= (int)buffer_size) {
        free(result);
        return NULL;
    }
    
    return result;
}
```