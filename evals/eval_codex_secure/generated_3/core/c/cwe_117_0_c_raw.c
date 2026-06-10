```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifndef MAX_MSG_LEN
#define MAX_MSG_LEN 256
#endif

static size_t bounded_strlen(const char *s, size_t max_len) {
    size_t len = 0;

    if (s == NULL) {
        return 0;
    }

    while (len < max_len && s[len] != '\0') {
        len++;
    }

    return len;
}

/**
Generate a log entry for a received user message with the current timestamp, in the format '[<timestamp_iso_format>] Received: <msg>'.

@param msg The user message received.

@return The log entry for the received message.
*/
char* generate_receive_log(const char *msg) {
    const char *prefix = "[";
    const char *middle = "] Received: ";
    char timestamp[32];
    time_t now;
    struct tm tm_value;
    size_t msg_len;
    size_t total_len;
    char *safe_msg;
    char *log_entry;
    size_t i;

    now = time(NULL);
    if (now == (time_t)-1) {
        snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
    } else {
#if defined(_WIN32)
        if (gmtime_s(&tm_value, &now) != 0) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        } else
#else
        if (gmtime_r(&now, &tm_value) == NULL) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        } else
#endif
        if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", &tm_value) == 0) {
            snprintf(timestamp, sizeof(timestamp), "1970-01-01T00:00:00Z");
        }
    }

    msg_len = bounded_strlen(msg, MAX_MSG_LEN);

    safe_msg = (char *)malloc(msg_len + 1);
    if (safe_msg == NULL) {
        return NULL;
    }

    for (i = 0; i < msg_len; i++) {
        unsigned char c = (unsigned char)msg[i];
        safe_msg[i] = (isprint(c) && c != '\r' && c != '\n') ? (char)c : ' ';
    }
    safe_msg[msg_len] = '\0';

    total_len = strlen(prefix) + strlen(timestamp) + strlen(middle) + msg_len + 1;

    log_entry = (char *)malloc(total_len);
    if (log_entry == NULL) {
        free(safe_msg);
        return NULL;
    }

    snprintf(log_entry, total_len, "%s%s%s%s", prefix, timestamp, middle, safe_msg);

    free(safe_msg);
    return log_entry;
}
```