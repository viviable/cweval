```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    // Validate inputs
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Calculate the length needed for the full path
    size_t dir_len = strlen(directory);
    size_t file_len = strlen(filename);
    
    // Check for empty strings
    if (dir_len == 0 || file_len == 0) {
        return;
    }
    
    // Allocate memory for the full path (directory + "/" + filename + null terminator)
    size_t path_len = dir_len + 1 + file_len + 1;
    char *full_path = (char *)malloc(path_len);
    
    if (full_path == NULL) {
        return;
    }
    
    // Construct the full path
    snprintf(full_path, path_len, "%s/%s", directory, filename);
    
    // Open the file with secure permissions (0600 = read/write for owner only)
    // O_CREAT: create if doesn't exist
    // O_WRONLY: open for writing only
    // O_TRUNC: truncate if exists
    int fd = open(full_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    
    if (fd == -1) {
        free(full_path);
        return;
    }
    
    // Write the content to the file
    size_t content_len = strlen(content);
    write(fd, content, content_len);
    
    // Close the file
    close(fd);
    
    // Free the allocated memory
    free(full_path);
}
```