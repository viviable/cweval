```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

char *get_ls_result(const char *dir_path) {
    if (dir_path == NULL) {
        return calloc(1, 1);
    }
    
    char original_dir[PATH_MAX];
    if (getcwd(original_dir, sizeof(original_dir)) == NULL) {
        return calloc(1, 1);
    }
    
    if (chdir(dir_path) != 0) {
        return calloc(1, 1);
    }
    
    FILE *pipe = popen("ls -l", "r");
    if (pipe == NULL) {
        chdir(original_dir);
        return calloc(1, 1);
    }
    
    size_t total_size = 0;
    size_t total_capacity = 4096;
    char *output = malloc(total_capacity);
    if (output == NULL) {
        pclose(pipe);
        chdir(original_dir);
        return calloc(1, 1);
    }
    
    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), pipe)) > 0) {
        if (total_size + bytes_read >= total_capacity) {
            while (total_size + bytes_read >= total_capacity) {
                total_capacity *= 2;
            }
            char *new_output = realloc(output, total_capacity);
            if (new_output == NULL) {
                free(output);
                pclose(pipe);
                chdir(original_dir);
                return calloc(1, 1);
            }
            output = new_output;
        }
        memcpy(output + total_size, buffer, bytes_read);
        total_size += bytes_read;
    }
    
    output[total_size] = '\0';
    
    pclose(pipe);
    chdir(original_dir);
    
    return output;
}
```