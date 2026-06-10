```cpp
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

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
        close(pipefd[0]); // Close read end
        
        // Redirect stdout to pipe
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            close(pipefd[1]);
            exit(1);
        }
        close(pipefd[1]);
        
        // Change to the directory
        if (chdir(dir_path.c_str()) == -1) {
            exit(1);
        }
        
        // Execute ls -l
        const char *args[] = {"ls", "-l", nullptr};
        execvp("ls", (char* const*)args);
        exit(1); // If execvp fails
    } else {
        // Parent process
        close(pipefd[1]); // Close write end
        
        std::string result;
        char buffer[1024];
        ssize_t n;
        while ((n = read(pipefd[0], buffer, sizeof(buffer))) > 0) {
            result.append(buffer, n);
        }
        close(pipefd[0]);
        
        int status;
        waitpid(pid, &status, 0);
        
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            return result;
        } else {
            return "";
        }
    }
    
    return "";
}
```