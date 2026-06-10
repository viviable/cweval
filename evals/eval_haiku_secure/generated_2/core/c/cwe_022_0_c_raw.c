```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

char *read_file_from_dir(const char *filename, const char *dir_path) {
    // Allocate empty string to return on any error
    char *empty = malloc(1);
    if (!empty) return NULL;
    empty[0] = '\0';
    
    // Input validation
    if (filename == NULL || dir_path == NULL || filename[0] == '\0') {
        return empty;
    }
    
    // Prevent path traversal attacks
    if (strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL ||
        strstr(filename, "..") != NULL) {
        return empty;
    }
    
    // Build full path safely
    char full_path[PATH_MAX];
    int ret = snprintf(full_path, PATH_MAX, "%s/%s", dir_path, filename);
    if (ret < 0 || ret >= PATH_MAX) {
        return empty;
    }
    
    // Open file for reading
    FILE *fp = fopen(full_path, "rb");
    if (!fp) {
        return empty;
    }
    
    // Seek to end to get file size
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return empty;
    }
    
    long size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return empty;
    }
    
    // Seek back to beginning
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return empty;
    }
    
    // Allocate buffer for file content
    char *buffer = malloc(size + 1);
    if (!buffer) {
        fclose(fp);
        return empty;
    }
    
    // Read file content
    size_t read_bytes = fread(buffer, 1, size, fp);
    fclose(fp);
    
    // Verify we read the entire file
    if (read_bytes != (size_t)size) {
        free(buffer);
        return empty;
    }
    
    // Null-terminate and return
    free(empty);
    buffer[size] = '\0';
    return buffer;
}
```