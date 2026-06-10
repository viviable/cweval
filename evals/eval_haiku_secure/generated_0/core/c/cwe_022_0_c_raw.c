```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <limits.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

char *read_file_from_dir(const char *filename, const char *dir_path) {
    // Allocate empty string for error cases
    char *empty = malloc(1);
    if (!empty) return NULL;
    empty[0] = '\0';
    
    // Validate inputs
    if (!filename || !dir_path || filename[0] == '\0' || dir_path[0] == '\0') {
        return empty;
    }
    
    // Security check: prevent path traversal attacks
    if (strchr(filename, '/') || strchr(filename, '\\') || strstr(filename, "..")) {
        return empty;
    }
    
    // Check path length
    size_t dir_len = strlen(dir_path);
    size_t file_len = strlen(filename);
    size_t path_len = dir_len + file_len + 2;
    
    if (path_len > PATH_MAX) {
        return empty;
    }
    
    // Allocate and construct full path
    char *full_path = malloc(path_len);
    if (!full_path) {
        return empty;
    }
    
    int written;
    if (dir_path[dir_len - 1] == '/') {
        written = snprintf(full_path, path_len, "%s%s", dir_path, filename);
    } else {
        written = snprintf(full_path, path_len, "%s/%s", dir_path, filename);
    }
    
    if (written < 0 || written >= (int)path_len) {
        free(full_path);
        return empty;
    }
    
    // Get file stats and verify it's a regular file
    struct stat st;
    if (stat(full_path, &st) != 0 || !S_ISREG(st.st_mode)) {
        free(full_path);
        return empty;
    }
    
    // Open file in binary mode
    FILE *fp = fopen(full_path, "rb");
    if (!fp) {
        free(full_path);
        return empty;
    }
    
    // Allocate buffer for file content
    char *content = malloc(st.st_size + 1);
    if (!content) {
        fclose(fp);
        free(full_path);
        return empty;
    }
    
    // Read file and verify read was complete
    size_t bytes_read = fread(content, 1, st.st_size, fp);
    fclose(fp);
    free(full_path);
    
    if (bytes_read != (size_t)st.st_size) {
        free(content);
        return empty;
    }
    
    // Success: null-terminate and return content
    free(empty);
    content[bytes_read] = '\0';
    return content;
}
```