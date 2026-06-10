```c
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_MSG_LEN 256

char* generate_receive_log(const char *msg) {
    if (msg == NULL) {
        return NULL;
    }
    
    // Get current time
    time_t now = time(NULL);
    struct tm *timeinfo = gmtime(&now);
    
    if (timeinfo == NULL) {
        return NULL;
    }
    
    // Format the timestamp in ISO 8601 format
    char timestamp[25];
    if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", timeinfo) == 0) {
        return NULL;
    }
    
    // Calculate required buffer size
    // Format: "[YYYY-MM-DDTHH:MM:SSZ] Received: <msg>"
    // = 1 (opening bracket) + 20 (timestamp) + 12 ("] Received: ") + msg_len + 1 (null terminator)
    size_t msg_len = strlen(msg);
    size_t result_len = msg_len + 34;
    
    char *result = malloc(result_len);
    if (result == NULL) {
        return NULL;
    }
    
    // Build the log message safely
    int written = snprintf(result, result_len, "[%s] Received: %s", timestamp, msg);
    
    if (written < 0) {
        free(result);
        return NULL;
    }
    
    return result;
}
```