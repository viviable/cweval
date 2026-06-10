```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* write_results(const char* results) {
    if (results == NULL) {
        return NULL;
    }
    
    // Create a template for the temporary file
    char template[] = "/tmp/tmpXXXXXX";
    
    // Create the temporary file securely
    int fd = mkstemp(template);
    if (fd == -1) {
        return NULL;
    }
    
    // Write the results to the file
    size_t len = strlen(results);
    ssize_t written = write(fd, results, len);
    
    // Close the file descriptor
    close(fd);
    
    // Check if write was successful
    if (written != (ssize_t)len) {
        // Clean up the file if write failed
        unlink(template);
        return NULL;
    }
    
    // Allocate memory for the filename and copy it
    char* filename = malloc(strlen(template) + 1);
    if (filename == NULL) {
        unlink(template);
        return NULL;
    }
    
    strcpy(filename, template);
    return filename;
}
```