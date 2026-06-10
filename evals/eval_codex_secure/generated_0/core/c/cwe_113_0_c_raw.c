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
    HeaderEntry new_entry;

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

    if (strlen(header_key) >= sizeof(new_entry.key) ||
        strlen(info_content) >= sizeof(new_entry.value)) {
        return header;
    }

    index = find_header_index(header, header_key);

    if (index >= 0) {
        strcpy(header->entries[index].value, info_content);
        return header;
    }

    if (header->count >= HEADER_SIZE) {
        return header;
    }

    strcpy(new_entry.key, header_key);
    strcpy(new_entry.value, info_content);

    header->entries[header->count] = new_entry;
    header->count++;

    return header;
}
```