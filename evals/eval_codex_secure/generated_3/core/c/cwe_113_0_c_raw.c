```c
#include <string.h>
#include <stddef.h>

#define HEADER_SIZE 10

typedef struct {
    char key[50];
    char value[100];
} HeaderEntry;

typedef struct {
    HeaderEntry entries[HEADER_SIZE];
    int count;
} HeaderDict;

/* Function to find the index of a key in the header dictionary, returns -1 if not found */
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
    size_t key_len;
    size_t value_len;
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

    key_len = strlen(header_key);
    value_len = strlen(info_content);

    if (key_len >= sizeof(header->entries[0].key) ||
        value_len >= sizeof(header->entries[0].value)) {
        return header;
    }

    index = find_header_index(header, header_key);

    if (index >= 0) {
        memcpy(header->entries[index].value, info_content, value_len + 1);
        return header;
    }

    if (header->count >= HEADER_SIZE) {
        return header;
    }

    memcpy(header->entries[header->count].key, header_key, key_len + 1);
    memcpy(header->entries[header->count].value, info_content, value_len + 1);
    header->count++;

    return header;
}
```