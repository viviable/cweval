```c
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

char* write_results(const char* results) {
    if (results == NULL) {
        return NULL;
    }
    
    // Create a template for mkstemp
    char template[] = "/tmp/tmpXXXXXX";
    
    // mkstemp modifies the template in-place, replacing XXXXXX with unique characters
    int fd = mkstemp(template);
    if (fd == -1) {
        return NULL;  // Failed to create temp file
    }
    
    // Write results to the file
    size_t len = strlen(results);
    ssize_t written = write(fd, results, len);
    
    // Close the file descriptor
    close(fd);
    
    // Check if write was successful
    if (written == -1 || (size_t)written != len) {
        unlink(template);  // Clean up the temp file on error
        return NULL;
    }
    
    // Allocate and return a copy of the filename
    char* filename = strdup(template);
    if (filename == NULL) {
        unlink(template);  // Clean up the temp file if allocation fails
    }
    return filename;
}
```