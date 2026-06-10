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
#define MAX_MSG_LEN 256

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char* generate_receive_log(const char *msg) {
    const char *safe_msg = (msg != NULL) ? msg : "";
    size_t msg_len = 0;
    char timestamp[32];
    time_t now;
    struct tm tm_value;
    int time_ok = 0;

    while (msg_len < MAX_MSG_LEN && safe_msg[msg_len] != '\0') {
        msg_len++;
    }

    now = time(NULL);
    if (now != (time_t)-1) {
#if defined(_WIN32)
        if (gmtime_s(&tm_value, &now) == 0) {
            time_ok = 1;
        }
#elif defined(__STDC_LIB_EXT1__)
        if (gmtime_s(&now, &tm_value) == 0) {
            time_ok = 1;
        }
#else
        struct tm *tmp = gmtime(&now);
        if (tmp != NULL) {
            tm_value = *tmp;
            time_ok = 1;
        }
#endif
    }

    if (time_ok) {
        if (strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", &tm_value) == 0) {
            strcpy(timestamp, "1970-01-01T00:00:00Z");
        }
    } else {
        strcpy(timestamp, "1970-01-01T00:00:00Z");
    }

    {
        const char prefix[] = "[";
        const char middle[] = "] Received: ";
        size_t total_len = strlen(prefix) + strlen(timestamp) + strlen(middle) + msg_len;
        char *log_entry = (char *)malloc(total_len + 1);

        if (log_entry == NULL) {
            return NULL;
        }

        snprintf(log_entry, total_len + 1, "[%s] Received: %.*s",
                 timestamp, (int)msg_len, safe_msg);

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
