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
    
    // Get current time
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return NULL;
    }
    
    struct tm *time_info = localtime(&now);
    if (time_info == NULL) {
        return NULL;
    }
    
    // Format timestamp in ISO format (e.g., "2026-06-08T14:30:45")
    char timestamp[32];
    size_t ts_len = strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%S", time_info);
    if (ts_len == 0) {
        return NULL;
    }
    
    // Calculate required buffer size for: "[timestamp] Received: msg"
    size_t msg_len = strlen(msg);
    size_t total_len = 1 + ts_len + 12 + msg_len + 1;  // '[' + timestamp + '] Received: ' + msg + '\0'
    
    // Allocate memory for the log entry
    char *log_entry = (char *)malloc(total_len);
    if (log_entry == NULL) {
        return NULL;
    }
    
    // Build the log string safely
    int written = snprintf(log_entry, total_len, "[%s] Received: %s", timestamp, msg);
    if (written < 0 || (size_t)written >= total_len) {
        free(log_entry);
        return NULL;
    }
    
    return log_entry;
}
```