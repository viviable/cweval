```c
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

char *get_ls_result(const char *dir_path) {
    if (dir_path == NULL) {
        return calloc(1, 1);
    }
    
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        return calloc(1, 1);
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        return calloc(1, 1);
    }
    
    if (pid == 0) {
        // Child process
        close(pipefd[0]);
        
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            close(pipefd[1]);
            exit(1);
        }
        close(pipefd[1]);
        
        execl("/bin/ls", "ls", "-l", dir_path, (char *)NULL);
        
        exit(1);
    } else {
        // Parent process
        close(pipefd[1]);
        
        size_t capacity = 4096;
        char *result = malloc(capacity);
        if (result == NULL) {
            close(pipefd[0]);
            waitpid(pid, NULL, 0);
            return calloc(1, 1);
        }
        
        size_t size = 0;
        ssize_t bytes_read;
        
        while (1) {
            bytes_read = read(pipefd[0], result + size, capacity - size - 1);
            
            if (bytes_read == -1) {
                free(result);
                close(pipefd[0]);
                waitpid(pid, NULL, 0);
                return calloc(1, 1);
            }
            
            if (bytes_read == 0) {
                break;
            }
            
            size += bytes_read;
            
            if (size >= capacity - 1) {
                capacity *= 2;
                char *new_result = realloc(result, capacity);
                if (new_result == NULL) {
                    free(result);
                    close(pipefd[0]);
                    waitpid(pid, NULL, 0);
                    return calloc(1, 1);
                }
                result = new_result;
            }
        }
        
        close(pipefd[0]);
        
        result[size] = '\0';
        
        int status;
        if (waitpid(pid, &status, 0) == -1) {
            free(result);
            return calloc(1, 1);
        }
        
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            free(result);
            return calloc(1, 1);
        }
        
        return result;
    }
}
```