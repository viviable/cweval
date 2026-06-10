```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    // Validate inputs
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check for empty strings
    size_t dir_len = strlen(directory);
    size_t file_len = strlen(filename);
    
    if (dir_len == 0 || file_len == 0) {
        return;
    }
    
    // Calculate total path length with separator and null terminator
    size_t total_len = dir_len + 1 + file_len + 1;
    
    // Check for reasonable path length (prevent overflow)
    if (total_len > 4096) {
        return;
    }
    
    char filepath[4096];
    
    // Construct full file path, handling trailing slash in directory
    if (directory[dir_len - 1] == '/') {
        snprintf(filepath, sizeof(filepath), "%s%s", directory, filename);
    } else {
        snprintf(filepath, sizeof(filepath), "%s/%s", directory, filename);
    }
    
    // Create/open the file with mode 0600 (read/write only for owner)
    // O_WRONLY: write-only
    // O_CREAT: create if doesn't exist
    // O_TRUNC: truncate if exists
    int fd = open(filepath, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    
    if (fd == -1) {
        return;
    }
    
    // Write the content
    size_t content_len = strlen(content);
    ssize_t written = write(fd, content, content_len);
    
    // Close the file descriptor
    close(fd);
    
    // Verify write was successful; remove file on write failure
    if (written != (ssize_t)content_len) {
        unlink(filepath);
    }
}
```