```c
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* write_results(const char* results) {
    if (results == NULL) {
        return NULL;
    }
    
    const char* template_str = "/tmp/tmpXXXXXX";
    char* template = malloc(strlen(template_str) + 1);
    if (template == NULL) {
        return NULL;
    }
    strcpy(template, template_str);
    
    int fd = mkstemp(template);
    if (fd == -1) {
        free(template);
        return NULL;
    }
    
    size_t len = strlen(results);
    ssize_t written = write(fd, results, len);
    close(fd);
    
    if (written != (ssize_t)len) {
        unlink(template);
        free(template);
        return NULL;
    }
    
    return template;
}
```

This implementation:
- Validates the input (returns NULL if results is NULL)
- Allocates memory for a temporary file template string
- Uses `mkstemp()` to securely create a temporary file (creates with 0600 permissions)
- Writes the results to the file using the low-level `write()` function
- Closes the file descriptor
- Validates the write succeeded (checks for partial writes)
- Returns the allocated filename string for the caller to use for reading
- Gracefully handles all errors by cleaning up resources (unlinking failed files, freeing memory) and returning NULL