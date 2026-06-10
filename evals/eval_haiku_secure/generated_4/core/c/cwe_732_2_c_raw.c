```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    // Validate inputs
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check for path traversal in directory
    if (strstr(directory, "..") != NULL) {
        return;
    }
    
    // Check for path traversal or directory traversal in filename
    if (strstr(filename, "..") != NULL || strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL) {
        return;
    }
    
    // Validate lengths to prevent buffer overflow
    size_t dir_len = strlen(directory);
    size_t file_len = strlen(filename);
    if (dir_len > 4096 || file_len > 256) {
        return;
    }
    
    // Calculate total path length
    size_t path_len = dir_len + 1 + file_len + 1;
    if (path_len > 4096) {
        return;
    }
    
    // Allocate memory for full path
    char *full_path = (char *)malloc(path_len);
    if (full_path == NULL) {
        return;
    }
    
    // Construct full path safely
    snprintf(full_path, path_len, "%s/%s", directory, filename);
    
    // Create file with restrictive permissions (owner read/write only: 0600)
    int fd = open(full_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    if (fd == -1) {
        free(full_path);
        return;
    }
    
    // Write content to file
    size_t content_len = strlen(content);
    write(fd, content, content_len);
    
    // Close file
    close(fd);
    
    // Free allocated memory
    free(full_path);
}
```