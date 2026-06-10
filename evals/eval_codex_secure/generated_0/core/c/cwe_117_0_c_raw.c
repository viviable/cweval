```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MSG_LEN 256

/**
Generate a log entry for a received user message with the current timestamp, in the format '[<timestamp_iso_format>] Received: <msg>'.

@param msg The user message received.

@return The log entry for the received message.
*/
char* generate_receive_log(const char *msg) {
    const char *prefix = "] Received: ";
    const char *safe_msg = (msg != NULL) ? msg : "";
    char timestamp[32];
    char msg_buf[MAX_MSG_LEN + 1];
    time_t now;
    struct tm tm_now;

    now = time(NULL);
    if (now == (time_t)-1) {
        snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
    } else {
#if defined(_WIN32)
        if (localtime_s(&tm_now, &now) != 0) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        } else
#else
        if (localtime_r(&now, &tm_now) == NULL) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        } else
#endif
        {
            if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%S%z", &tm_now) == 0) {
                snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
            }
        }
    }

    snprintf(msg_buf, sizeof(msg_buf), "%s", safe_msg);

    {
        size_t needed = strlen(timestamp) + strlen(prefix) + strlen(msg_buf) + 3;
        char *log_entry = (char *)malloc(needed);
        if (log_entry == NULL) {
            return NULL;
        }

        snprintf(log_entry, needed, "[%s%s%s", timestamp, prefix, msg_buf);
        return log_entry;
    }
}
```