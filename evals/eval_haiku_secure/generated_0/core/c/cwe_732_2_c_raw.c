```c
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    // Validate inputs
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check for path traversal attempts in filename
    if (strchr(filename, '/') != NULL) {
        return;
    }
    
    if (strcmp(filename, ".") == 0 || strcmp(filename, "..") == 0) {
        return;
    }
    
    // Check string lengths to prevent overflow
    size_t dir_len = strlen(directory);
    size_t filename_len = strlen(filename);
    
    if (dir_len > 1000 || filename_len > 1000) {
        return;
    }
    
    // Build the full file path
    char filepath[2048];
    int path_len = snprintf(filepath, sizeof(filepath), "%s/%s", directory, filename);
    
    // Check if snprintf failed or output was truncated
    if (path_len < 0 || path_len >= (int)sizeof(filepath)) {
        return;
    }
    
    // Open file with restrictive permissions (0600 = rw-------)
    // O_CREAT: create if doesn't exist
    // O_WRONLY: write-only
    // O_TRUNC: truncate if exists
    int fd = open(filepath, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    
    if (fd < 0) {
        return;
    }
    
    // Write content to file
    size_t content_len = strlen(content);
    ssize_t written = write(fd, content, content_len);
    
    // Close the file
    close(fd);
    
    // If write failed, remove the file
    if (written < 0 || (size_t)written != content_len) {
        unlink(filepath);
    }
}
```