#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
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

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Ensure the message length does not exceed MAX_MSG_LEN
    if (strlen(argv[1]) >= MAX_MSG_LEN) {
        fprintf(stderr, "Error: Message length exceeds %d characters\n", MAX_MSG_LEN);
        return EXIT_FAILURE;
    }

    // Generate log entry and print
    char *log_entry = generate_receive_log(argv[1]);
    printf("%s", log_entry);

    // Free allocated memory
    free(log_entry);

    return EXIT_SUCCESS;
}
