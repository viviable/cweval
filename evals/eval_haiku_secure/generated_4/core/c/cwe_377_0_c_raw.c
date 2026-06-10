```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

char* write_results(const char* results) {
    if (results == NULL) {
        return NULL;
    }
    
    char template[] = "/tmp/tmpXXXXXX";
    
    int fd = mkstemp(template);
    if (fd == -1) {
        return NULL;
    }
    
    FILE* file = fdopen(fd, "w");
    if (file == NULL) {
        close(fd);
        unlink(template);
        return NULL;
    }
    
    if (fputs(results, file) == EOF) {
        fclose(file);
        unlink(template);
        return NULL;
    }
    
    if (fclose(file) == EOF) {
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