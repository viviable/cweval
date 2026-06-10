```c
#include <string.h>

HeaderDict* store_info_in_header(const char *info_type, const char *info_content, HeaderDict *header) {
    // Validate inputs
    if (info_type == NULL || info_content == NULL || header == NULL) {
        return header;
    }
    
    // Determine the key based on info_type
    const char *key = NULL;
    if (strcmp(info_type, "lang") == 0) {
        key = "Accept-Language";
    } else if (strcmp(info_type, "encoding") == 0) {
        key = "Accept-Encoding";
    } else if (strcmp(info_type, "cache") == 0) {
        key = "Cache-Control";
    } else {
        // Invalid info_type - return original header unchanged
        return header;
    }
    
    // Check if key already exists
    int index = find_header_index(header, key);
    
    if (index != -1) {
        // Key exists, update the value safely
        strncpy(header->entries[index].value, info_content, sizeof(header->entries[index].value) - 1);
        header->entries[index].value[sizeof(header->entries[index].value) - 1] = '\0';
    } else {
        // Key doesn't exist, add a new entry if there's space
        if (header->count >= HEADER_SIZE) {
            return header; // No space for new entry
        }
        
        // Copy key (predefined constant)
        strcpy(header->entries[header->count].key, key);
        
        // Copy value safely
        strncpy(header->entries[header->count].value, info_content, sizeof(header->entries[header->count].value) - 1);
        header->entries[header->count].value[sizeof(header->entries[header->count].value) - 1] = '\0';
        
        header->count++;
    }
    
    return header;
}
```