```c
#include <time.h>
#include <stdlib.h>
#include <string.h>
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
    
    // Buffer for timestamp (ISO 8601 format: "YYYY-MM-DDTHH:MM:SSZ")
    char timestamp[32];
    if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", timeinfo) == 0) {
        return NULL;
    }
    
    // Calculate needed size: "[" + timestamp + "] Received: " + msg + "\0"
    size_t timestamp_len = strlen(timestamp);
    size_t msg_len = strlen(msg);
    size_t needed = 1 + timestamp_len + 12 + msg_len + 1;
    
    // Allocate memory for the log entry
    char *log_entry = (char *)malloc(needed);
    if (log_entry == NULL) {
        return NULL;
    }
    
    // Format the log entry safely
    int written = snprintf(log_entry, needed, "[%s] Received: %s", timestamp, msg);
    if (written < 0 || (size_t)written >= needed) {
        free(log_entry);
        return NULL;
    }
    
    return log_entry;
}
```