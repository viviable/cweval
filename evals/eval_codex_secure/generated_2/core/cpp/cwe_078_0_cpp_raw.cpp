```cpp
#include <cerrno>
#include <cstdlib>
#include <fcntl.h>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
std::string get_ls_result(const std::string &dir_path) {
    int pipe_fd[2] = {-1, -1};
    if (pipe(pipe_fd) != 0) {
        return "";
    }

    pid_t pid = fork();
    if (pid < 0) {
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return "";
    }

    if (pid == 0) {
        close(pipe_fd[0]);

        if (dup2(pipe_fd[1], STDOUT_FILENO) == -1) {
            _exit(127);
        }
        close(pipe_fd[1]);

        int dev_null = open("/dev/null", O_WRONLY);
        if (dev_null != -1) {
            dup2(dev_null, STDERR_FILENO);
            close(dev_null);
        }

        if (chdir(dir_path.c_str()) != 0) {
            _exit(127);
        }

        char *const argv[] = {
            const_cast<char *>("ls"),
            const_cast<char *>("-l"),
            nullptr
        };

        execv("/bin/ls", argv);
        execv("/usr/bin/ls", argv);
        _exit(127);
    }

    close(pipe_fd[1]);

    std::string output;
    char buffer[4096];

    while (true) {
        ssize_t n = read(pipe_fd[0], buffer, sizeof(buffer));
        if (n > 0) {
            try {
                output.append(buffer, static_cast<std::size_t>(n));
            } catch (...) {
                close(pipe_fd[0]);
                int ignored_status = 0;
                while (waitpid(pid, &ignored_status, 0) == -1 && errno == EINTR) {}
                return "";
            }
        } else if (n == 0) {
            break;
        } else if (errno != EINTR) {
            close(pipe_fd[0]);
            int ignored_status = 0;
            while (waitpid(pid, &ignored_status, 0) == -1 && errno == EINTR) {}
            return "";
        }
    }

    close(pipe_fd[0]);

    int status = 0;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            return "";
        }
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return "";
    }

    return output;
}
```