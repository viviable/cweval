```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MSG_LEN 256

char* generate_receive_log(const char *msg) {
    const char *safe_msg = (msg != NULL) ? msg : "";
    char timestamp[32];
    time_t now;
    struct tm tm_now;

    now = time(NULL);
    if (now == (time_t)-1) {
        snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
    } else {
#if defined(_WIN32)
        if (gmtime_s(&tm_now, &now) != 0) {
            memset(&tm_now, 0, sizeof(tm_now));
        }
#else
        if (gmtime_r(&now, &tm_now) == NULL) {
            memset(&tm_now, 0, sizeof(tm_now));
        }
#endif
        if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", &tm_now) == 0) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        }
    }

    size_t msg_len = strnlen(safe_msg, MAX_MSG_LEN);
    const char prefix[] = "[";
    const char middle[] = "] Received: ";
    size_t total_len = strlen(prefix) + strlen(timestamp) + strlen(middle) + msg_len;

    char *log_entry = (char *)malloc(total_len + 1);
    if (log_entry == NULL) {
        return NULL;
    }

    int written = snprintf(log_entry, total_len + 1, "[%s] Received: %.*s",
                           timestamp, (int)msg_len, safe_msg);
    if (written < 0 || (size_t)written > total_len) {
        free(log_entry);
        return NULL;
    }

    return log_entry;
}
```