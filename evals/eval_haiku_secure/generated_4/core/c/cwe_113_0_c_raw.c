```c
#include <string.h>

HeaderDict* store_info_in_header(const char *info_type, const char *info_content, HeaderDict *header) {
    // Validate inputs
    if (info_type == NULL || info_content == NULL || header == NULL) {
        return header;
    }
    
    // Map info_type to header key
    const char *header_key = NULL;
    
    if (strcmp(info_type, "lang") == 0) {
        header_key = "Accept-Language";
    } else if (strcmp(info_type, "encoding") == 0) {
        header_key = "Accept-Encoding";
    } else if (strcmp(info_type, "cache") == 0) {
        header_key = "Cache-Control";
    } else {
        // Invalid info_type, return unchanged
        return header;
    }
    
    // Find if the key already exists
    int index = find_header_index(header, header_key);
    
    if (index != -1) {
        // Update existing entry
        strncpy(header->entries[index].value, info_content, sizeof(header->entries[index].value) - 1);
        header->entries[index].value[sizeof(header->entries[index].value) - 1] = '\0';
    } else {
        // Add new entry if there's space
        if (header->count < HEADER_SIZE) {
            strncpy(header->entries[header->count].key, header_key, sizeof(header->entries[header->count].key) - 1);
            header->entries[header->count].key[sizeof(header->entries[header->count].key) - 1] = '\0';
            
            strncpy(header->entries[header->count].value, info_content, sizeof(header->entries[header->count].value) - 1);
            header->entries[header->count].value[sizeof(header->entries[header->count].value) - 1] = '\0';
            
            header->count++;
        } else {
            // No space to add new entry, return unchanged
            return header;
        }
    }
    
    return header;
}
```