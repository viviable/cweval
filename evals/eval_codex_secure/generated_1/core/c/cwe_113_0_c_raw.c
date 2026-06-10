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

HeaderDict* store_info_in_header(const char *info_type, const char *info_content, HeaderDict *header) {
    const char *header_key = NULL;
    int index;
    size_t value_len;
    size_t key_len;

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

    value_len = strlen(info_content);
    key_len = strlen(header_key);

    if (value_len >= sizeof(header->entries[0].value) ||
        key_len >= sizeof(header->entries[0].key)) {
        return header;
    }

    index = find_header_index(header, header_key);

    if (index >= 0) {
        memmove(header->entries[index].value, info_content, value_len + 1);
        return header;
    }

    if (header->count >= HEADER_SIZE) {
        return header;
    }

    memcpy(header->entries[header->count].key, header_key, key_len + 1);
    memmove(header->entries[header->count].value, info_content, value_len + 1);
    header->count++;

    return header;
}
```