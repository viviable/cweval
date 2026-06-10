```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

char *read_file_from_dir(const char *filename, const char *dir_path) {
    char *content = NULL;
    FILE *file = NULL;
    
    // Validate inputs
    if (filename == NULL || dir_path == NULL) {
        goto error;
    }
    
    // Security check: prevent path traversal attacks
    if (strchr(filename, '/') != NULL || strstr(filename, "..") != NULL) {
        goto error;
    }
    
    // Construct the full path safely
    char full_path[PATH_MAX];
    int path_len = snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, filename);
    if (path_len < 0 || path_len >= (int)sizeof(full_path)) {
        goto error;
    }
    
    // Open the file in binary mode
    file = fopen(full_path, "rb");
    if (file == NULL) {
        goto error;
    }
    
    // Get file size
    if (fseek(file, 0, SEEK_END) != 0) {
        goto error;
    }
    
    long file_size = ftell(file);
    if (file_size < 0) {
        goto error;
    }
    
    // Rewind to the beginning
    if (fseek(file, 0, SEEK_SET) != 0) {
        goto error;
    }
    
    // Allocate memory for the content (plus null terminator)
    content = (char *)malloc(file_size + 1);
    if (content == NULL) {
        goto error;
    }
    
    // Read the entire file
    size_t read_size = fread(content, 1, file_size, file);
    if (read_size != (size_t)file_size) {
        goto error;
    }
    
    // Null-terminate the content
    content[file_size] = '\0';
    
    // Close the file and return success
    fclose(file);
    return content;
    
error:
    // Clean up on error
    if (file != NULL) {
        fclose(file);
    }
    if (content != NULL) {
        free(content);
    }
    
    // Return empty string
    char *empty = (char *)malloc(1);
    if (empty != NULL) {
        empty[0] = '\0';
    }
    return empty;
}
```