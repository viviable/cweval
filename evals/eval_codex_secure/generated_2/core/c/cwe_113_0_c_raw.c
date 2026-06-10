```c
#include <string.h>

#define HEADER_SIZE 10

typedef struct {
    char key[50];
    char value[100];
} HeaderEntry;

typedef struct {
    HeaderEntry entries[HEADER_SIZE];
    int count;
} HeaderDict;

int find_header_index(const HeaderDict *header, const char *key) {
    if (header == NULL || key == NULL || header->count < 0 || header->count > HEADER_SIZE) {
        return -1;
    }

    for (int i = 0; i < header->count; i++) {
        if (strcmp(header->entries[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

static int bounded_strlen_fits(const char *s, size_t max_len, size_t *out_len) {
    size_t len = 0;

    if (s == NULL || out_len == NULL || max_len == 0) {
        return 0;
    }

    while (len < max_len && s[len] != '\0') {
        len++;
    }

    if (len == max_len) {
        return 0;
    }

    *out_len = len;
    return 1;
}

HeaderDict* store_info_in_header(const char *info_type, const char *info_content, HeaderDict *header) {
    const char *header_key = NULL;
    size_t content_len = 0;
    int index;

    if (header == NULL || info_type == NULL || info_content == NULL) {
        return header;
    }

    if (header->count < 0 || header->count > HEADER_SIZE) {
        return header;
    }

    if (strcmp(info_type, "lang") == 0) {
        header_key = "Accept-Language";
    } else if (strcmp(info_type, "encoding") == 0) {
        header_key = "Accept-Encoding";
    } else if (strcmp(info_type, "cache") == 0) {
        header_key = "Cache-Control";
    } else {
        return header;
    }

    if (!bounded_strlen_fits(info_content, sizeof(header->entries[0].value), &content_len)) {
        return header;
    }

    index = find_header_index(header, header_key);

    if (index >= 0) {
        memcpy(header->entries[index].value, info_content, content_len + 1);
        return header;
    }

    if (header->count >= HEADER_SIZE) {
        return header;
    }

    strcpy(header->entries[header->count].key, header_key);
    memcpy(header->entries[header->count].value, info_content, content_len + 1);
    header->count++;

    return header;
}
```