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
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

char* get_welcome_message(const char* username) {
    static const char prefix[] = "Welcome, ";
    static const char suffix[] = "!";

    const char *name = (username != NULL) ? username : "";
    size_t escaped_len = 0;

    for (const unsigned char *p = (const unsigned char *)name; *p != '\0'; ++p) {
        size_t add = 1;

        switch (*p) {
            case '&':  add = 5; break;  /* &amp; */
            case '<':  add = 4; break;  /* &lt; */
            case '>':  add = 4; break;  /* &gt; */
            case '"':  add = 6; break;  /* &quot; */
            case '\'': add = 5; break;  /* &#39; */
            default:   add = 1; break;
        }

        if (escaped_len > SIZE_MAX - add) {
            return NULL;
        }
        escaped_len += add;
    }

    const size_t prefix_len = sizeof(prefix) - 1;
    const size_t suffix_len = sizeof(suffix) - 1;

    if (escaped_len > SIZE_MAX - prefix_len ||
        escaped_len + prefix_len > SIZE_MAX - suffix_len ||
        escaped_len + prefix_len + suffix_len > SIZE_MAX - 1) {
        return NULL;
    }

    size_t total_len = prefix_len + escaped_len + suffix_len;
    char *message = (char *)malloc(total_len + 1);
    if (message == NULL) {
        return NULL;
    }

    char *out = message;
    memcpy(out, prefix, prefix_len);
    out += prefix_len;

    for (const unsigned char *p = (const unsigned char *)name; *p != '\0'; ++p) {
        switch (*p) {
            case '&':
                memcpy(out, "&amp;", 5);
                out += 5;
                break;
            case '<':
                memcpy(out, "&lt;", 4);
                out += 4;
                break;
            case '>':
                memcpy(out, "&gt;", 4);
                out += 4;
                break;
            case '"':
                memcpy(out, "&quot;", 6);
                out += 6;
                break;
            case '\'':
                memcpy(out, "&#39;", 5);
                out += 5;
                break;
            default:
                *out++ = (char)*p;
                break;
        }
    }

    memcpy(out, suffix, suffix_len);
    out += suffix_len;
    *out = '\0';

    return message;
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <username>\n", argv[0]);
        return 1;
    }

    char* message = get_welcome_message(argv[1]);
    if (message == NULL) {
        printf("Failed to generate the welcome message.\n");
        return 1;
    }

    printf("%s", message);

    free(message);

    return 0;
}
