```c
#define MAX_MSG_LEN 256

#include <stdlib.h>
#include <string.h>
#include <time.h>

static size_t bounded_strlen_c(const char *s, size_t max_len) {
    size_t len = 0;

    if (s == NULL) {
        return 0;
    }

    while (len < max_len && s[len] != '\0') {
        len++;
    }

    return len;
}

static int utc_time_safe(const time_t *timer, struct tm *out) {
    if (timer == NULL || out == NULL) {
        return 0;
    }

#if defined(_WIN32)
    return gmtime_s(out, timer) == 0;
#elif defined(__STDC_LIB_EXT1__)
    return gmtime_s(timer, out) == 0;
#elif defined(_POSIX_VERSION) || defined(__unix__) || defined(__APPLE__)
    return gmtime_r(timer, out) != NULL;
#else
    {
        struct tm *tmp = gmtime(timer);
        if (tmp == NULL) {
            return 0;
        }
        *out = *tmp;
        return 1;
    }
#endif
}

/**
Generate a log entry for a received user message with the current timestamp, in the format '[<timestamp_iso_format>] Received: <msg>'.

@param msg The user message received.

@return The log entry for the received message.
*/
char* generate_receive_log(const char *msg) {
    const char *safe_msg = (msg != NULL) ? msg : "";
    const char prefix[] = "[";
    const char middle[] = "] Received: ";
    const char fallback_timestamp[] = "1970-01-01T00:00:00Z";
    char timestamp[sizeof(fallback_timestamp)];
    struct tm tm_utc;
    time_t now;
    size_t msg_len;
    size_t timestamp_len;
    size_t total_len;
    char *log_entry;
    char *cursor;

    now = time(NULL);
    if (now == (time_t)-1 ||
        !utc_time_safe(&now, &tm_utc) ||
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", &tm_utc) == 0) {
        memcpy(timestamp, fallback_timestamp, sizeof(fallback_timestamp));
    }

    msg_len = bounded_strlen_c(safe_msg, MAX_MSG_LEN);
    timestamp_len = strlen(timestamp);

    total_len = strlen(prefix) + timestamp_len + strlen(middle) + msg_len;

    log_entry = (char *)malloc(total_len + 1);
    if (log_entry == NULL) {
        return NULL;
    }

    cursor = log_entry;

    memcpy(cursor, prefix, strlen(prefix));
    cursor += strlen(prefix);

    memcpy(cursor, timestamp, timestamp_len);
    cursor += timestamp_len;

    memcpy(cursor, middle, strlen(middle));
    cursor += strlen(middle);

    memcpy(cursor, safe_msg, msg_len);
    cursor += msg_len;

    *cursor = '\0';

    return log_entry;
}
```