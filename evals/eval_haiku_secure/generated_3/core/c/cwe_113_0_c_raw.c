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
        // Invalid info_type
        return header;
    }
    
    // Check if the key already exists in the header
    int index = find_header_index(header, header_key);
    
    if (index != -1) {
        // Key exists, update the value
        // Ensure info_content fits in the value field
        if (strlen(info_content) >= sizeof(header->entries[index].value)) {
            return header;  // Content too long, return without changes
        }
        strcpy(header->entries[index].value, info_content);
    } else {
        // Key doesn't exist, add a new entry
        // Check if there's space for a new entry
        if (header->count >= HEADER_SIZE) {
            return header;  // No space available, return without changes
        }
        
        // Ensure header_key and info_content fit in their respective fields
        if (strlen(header_key) >= sizeof(header->entries[header->count].key) ||
            strlen(info_content) >= sizeof(header->entries[header->count].value)) {
            return header;  // Content too long, return without changes
        }
        
        // Add the new entry
        strcpy(header->entries[header->count].key, header_key);
        strcpy(header->entries[header->count].value, info_content);
        header->count++;
    }
    
    return header;
}
```