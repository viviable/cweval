```c
#include <string.h>

HeaderDict* store_info_in_header(const char *info_type, const char *info_content, HeaderDict *header) {
    // Validate input parameters
    if (info_type == NULL || info_content == NULL || header == NULL) {
        return header;
    }
    
    // Determine the header key based on info_type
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
    
    // Check if info_content is too long for the value buffer
    if (strlen(info_content) >= 100) {
        return header;
    }
    
    // Try to find existing entry
    int index = find_header_index(header, header_key);
    
    if (index != -1) {
        // Update existing entry
        strcpy(header->entries[index].value, info_content);
    } else {
        // Add new entry if there's space
        if (header->count >= HEADER_SIZE) {
            return header;  // No space, return original
        }
        
        strcpy(header->entries[header->count].key, header_key);
        strcpy(header->entries[header->count].value, info_content);
        header->count++;
    }
    
    return header;
}
```