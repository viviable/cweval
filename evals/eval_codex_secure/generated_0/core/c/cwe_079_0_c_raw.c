```c
#include <stdlib.h>
#include <string.h>
#include <limits.h>

char* get_welcome_message(const char* username) {
    static const char prefix[] = "Welcome, ";
    static const char suffix[] = "!";
    const char *name = username ? username : "";
    size_t escaped_len = 0;
    size_t prefix_len = sizeof(prefix) - 1;
    size_t suffix_len = sizeof(suffix) - 1;
    const unsigned char *p;
    char *message;
    char *out;

    for (p = (const unsigned char *)name; *p != '\0'; ++p) {
        size_t add;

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

    if (prefix_len > SIZE_MAX - escaped_len ||
        prefix_len + escaped_len > SIZE_MAX - suffix_len ||
        prefix_len + escaped_len + suffix_len > SIZE_MAX - 1) {
        return NULL;
    }

    message = (char *)malloc(prefix_len + escaped_len + suffix_len + 1);
    if (message == NULL) {
        return NULL;
    }

    out = message;
    memcpy(out, prefix, prefix_len);
    out += prefix_len;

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

    memcpy(out, suffix, suffix_len);
    out += suffix_len;
    *out = '\0';

    return message;
}
```