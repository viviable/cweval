```cpp
#include <string>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

std::string get_ls_result(const std::string &dir_path) {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        return "";
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        return "";
    }
    
    if (pid == 0) {
        // Child process
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            close(pipefd[1]);
            exit(127);
        }
        close(pipefd[1]);
        
        if (chdir(dir_path.c_str()) == -1) {
            exit(127);
        }
        
        execlp("ls", "ls", "-l", (char*)nullptr);
        exit(127);
    } else {
        // Parent process
        close(pipefd[1]);
        
        std::string result;
        char buffer[256];
        FILE* file = fdopen(pipefd[0], "r");
        if (file) {
            while (fgets(buffer, sizeof(buffer), file) != nullptr) {
                result += buffer;
            }
            fclose(file);
        } else {
            close(pipefd[0]);
        }
        
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            return result;
        }
    }
    
    return "";
}
```