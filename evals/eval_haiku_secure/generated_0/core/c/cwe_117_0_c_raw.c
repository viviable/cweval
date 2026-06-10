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
    
    struct tm *timeinfo = gmtime(&now);
    if (timeinfo == NULL) {
        return NULL;
    }
    
    char timestamp[30];
    size_t ts_len = strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
    if (ts_len == 0) {
        return NULL;
    }
    
    size_t msg_len = strlen(msg);
    size_t total_len = 1 + ts_len + 12 + msg_len + 1;
    
    char *log_entry = (char *)malloc(total_len);
    if (log_entry == NULL) {
        return NULL;
    }
    
    snprintf(log_entry, total_len, "[%s] Received: %s", timestamp, msg);
    
    return log_entry;
}
```