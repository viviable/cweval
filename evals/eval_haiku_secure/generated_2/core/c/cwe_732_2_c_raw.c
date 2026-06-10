```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check if filename contains path traversal attempts
    if (strchr(filename, '/') != NULL) {
        return;
    }
    
    size_t dir_len = strlen(directory);
    size_t file_len = strlen(filename);
    
    // Check individual lengths to prevent overflow
    if (dir_len > 4096 || file_len > 4096) {
        return;
    }
    
    // Calculate total path length needed
    int needs_slash = (dir_len > 0 && directory[dir_len - 1] != '/') ? 1 : 0;
    size_t full_path_len = dir_len + needs_slash + file_len + 1;
    
    if (full_path_len > 4096) {
        return;
    }
    
    char full_path[4096];
    
    // Safely construct the full path
    if (needs_slash) {
        int ret = snprintf(full_path, sizeof(full_path), "%s/%s", directory, filename);
        if (ret < 0 || ret >= (int)sizeof(full_path)) {
            return;
        }
    } else {
        int ret = snprintf(full_path, sizeof(full_path), "%s%s", directory, filename);
        if (ret < 0 || ret >= (int)sizeof(full_path)) {
            return;
        }
    }
    
    // Open the file with secure permissions (owner read/write only: 0600)
    // O_CREAT: create file if it doesn't exist
    // O_WRONLY: open for writing only
    // O_TRUNC: truncate if it exists
    int fd = open(full_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    
    if (fd < 0) {
        return;
    }
    
    // Write the content to the file
    size_t content_len = strlen(content);
    if (content_len > 0) {
        write(fd, content, content_len);
    }
    
    // Close the file descriptor
    close(fd);
}
```