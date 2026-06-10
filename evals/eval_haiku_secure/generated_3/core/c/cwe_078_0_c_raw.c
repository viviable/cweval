```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

char *get_ls_result(const char *dir_path) {
    if (dir_path == NULL) {
        char *result = malloc(1);
        if (result) result[0] = '\0';
        return result;
    }
    
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        char *result = malloc(1);
        if (result) result[0] = '\0';
        return result;
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        char *result = malloc(1);
        if (result) result[0] = '\0';
        return result;
    }
    
    if (pid == 0) {
        // Child process
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            exit(1);
        }
        close(pipefd[1]);
        
        if (chdir(dir_path) == -1) {
            exit(1);
        }
        
        execlp("ls", "ls", "-l", (char *)NULL);
        exit(1);
    } else {
        // Parent process
        close(pipefd[1]);
        
        char buffer[4096];
        size_t total_size = 0;
        char *result = NULL;
        ssize_t bytes_read;
        
        while ((bytes_read = read(pipefd[0], buffer, sizeof(buffer))) > 0) {
            char *new_result = realloc(result, total_size + bytes_read + 1);
            if (!new_result) {
                free(result);
                close(pipefd[0]);
                waitpid(pid, NULL, 0);
                result = malloc(1);
                if (result) result[0] = '\0';
                return result;
            }
            result = new_result;
            memcpy(result + total_size, buffer, bytes_read);
            total_size += bytes_read;
        }
        
        close(pipefd[0]);
        
        int status;
        waitpid(pid, &status, 0);
        
        if (!result) {
            result = malloc(1);
            if (result) result[0] = '\0';
            return result;
        }
        
        result[total_size] = '\0';
        
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            result[0] = '\0';
        }
        
        return result;
    }
}
```