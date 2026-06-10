```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* write_results(const char* results) {
    char template[] = "/tmp/results_XXXXXX";
    
    int fd = mkstemp(template);
    if (fd == -1) {
        return NULL;
    }
    
    if (results != NULL) {
        ssize_t written = write(fd, results, strlen(results));
        if (written == -1) {
            close(fd);
            unlink(template);
            return NULL;
        }
    }
    
    if (close(fd) == -1) {
        unlink(template);
        return NULL;
    }
    
    char* filename = malloc(strlen(template) + 1);
    if (filename == NULL) {
        unlink(template);
        return NULL;
    }
    
    strcpy(filename, template);
    return filename;
}
```