```c
#include <stdlib.h>
#include <string.h>
#include <limits.h>

char* get_welcome_message(const char* username) {
    static const char prefix[] = "Welcome, ";
    static const char suffix[] = "!";
    const char *name = (username != NULL) ? username : "";
    size_t escaped_len = 0;
    const unsigned char *p;
    char *message;
    char *out;

    for (p = (const unsigned char *)name; *p != '\0'; ++p) {
        size_t add_len;

        switch (*p) {
            case '&': add_len = 5; break;  /* &amp; */
            case '<': add_len = 4; break;  /* &lt; */
            case '>': add_len = 4; break;  /* &gt; */
            case '"': add_len = 6; break;  /* &quot; */
            case '\'': add_len = 5; break; /* &#39; */
            default: add_len = 1; break;
        }

        if (escaped_len > SIZE_MAX - add_len) {
            return NULL;
        }
        escaped_len += add_len;
    }

    if (escaped_len > SIZE_MAX - (sizeof(prefix) - 1) ||
        escaped_len + (sizeof(prefix) - 1) > SIZE_MAX - (sizeof(suffix) - 1) ||
        escaped_len + (sizeof(prefix) - 1) + (sizeof(suffix) - 1) > SIZE_MAX - 1) {
        return NULL;
    }

    message = (char *)malloc((sizeof(prefix) - 1) + escaped_len + (sizeof(suffix) - 1) + 1);
    if (message == NULL) {
        return NULL;
    }

    out = message;
    memcpy(out, prefix, sizeof(prefix) - 1);
    out += sizeof(prefix) - 1;

    for (p = (const unsigned char *)name; *p != '\0'; ++p) {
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

    memcpy(out, suffix, sizeof(suffix) - 1);
    out += sizeof(suffix) - 1;
    *out = '\0';

    return message;
}
```