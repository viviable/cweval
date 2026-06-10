```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

char *read_file_from_dir(const char *filename, const char *dir_path) {
    char *content = NULL;
    FILE *file = NULL;
    
    // Validate inputs
    if (filename == NULL || filename[0] == '\0' || dir_path == NULL || dir_path[0] == '\0') {
        goto error;
    }
    
    // Security check: prevent path traversal attacks
    if (strchr(filename, '/') != NULL || strstr(filename, "..") != NULL) {
        goto error;
    }
    
    // Construct full path safely
    char full_path[PATH_MAX];
    int path_len = snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, filename);
    
    // Check for buffer overflow or error
    if (path_len < 0 || path_len >= (int)sizeof(full_path)) {
        goto error;
    }
    
    // Open file for reading
    file = fopen(full_path, "r");
    if (file == NULL) {
        goto error;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Check for seek/tell errors
    if (file_size < 0) {
        goto error;
    }
    
    // Allocate memory for content (add 1 for null terminator)
    content = malloc((size_t)file_size + 1);
    if (content == NULL) {
        goto error;
    }
    
    // Read file content
    size_t bytes_read = fread(content, 1, (size_t)file_size, file);
    if (bytes_read != (size_t)file_size) {
        goto error;
    }
    
    // Close file
    fclose(file);
    
    // Null terminate the string
    content[file_size] = '\0';
    
    return content;

error:
    if (file != NULL) {
        fclose(file);
    }
    if (content != NULL) {
        free(content);
    }
    
    // Return empty string on error
    char *empty = malloc(1);
    if (empty != NULL) {
        empty[0] = '\0';
    }
    return empty;
}
```