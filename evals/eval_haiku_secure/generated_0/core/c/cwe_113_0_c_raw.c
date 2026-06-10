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
        // Invalid info_type, return original header
        return header;
    }
    
    // Check if info_content fits in value buffer (100 bytes including null terminator)
    if (strlen(info_content) >= 100) {
        return header;
    }
    
    // Find if key already exists
    int index = find_header_index(header, header_key);
    
    if (index != -1) {
        // Key exists, update value
        strcpy(header->entries[index].value, info_content);
    } else {
        // Key doesn't exist, check if there's space for new entry
        if (header->count >= HEADER_SIZE) {
            return header;
        }
        
        // Add new entry
        strcpy(header->entries[header->count].key, header_key);
        strcpy(header->entries[header->count].value, info_content);
        header->count++;
    }
    
    return header;
}
```