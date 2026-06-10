```cpp
#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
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
        close(pipefd[0]);

        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            _exit(127);
        }
        close(pipefd[1]);

        int dev_null = open("/dev/null", O_WRONLY);
        if (dev_null != -1) {
            dup2(dev_null, STDERR_FILENO);
            close(dev_null);
        }

        if (chdir(dir_path.c_str()) == -1) {
            _exit(127);
        }

        execlp("ls", "ls", "-l", static_cast<char *>(nullptr));
        _exit(127);
    }

    close(pipefd[1]);

    std::string output;
    char buffer[4096];
    bool read_error = false;

    while (true) {
        ssize_t bytes_read = read(pipefd[0], buffer, sizeof(buffer));
        if (bytes_read > 0) {
            try {
                output.append(buffer, static_cast<std::size_t>(bytes_read));
            } catch (...) {
                read_error = true;
                break;
            }
        } else if (bytes_read == 0) {
            break;
        } else if (errno != EINTR) {
            read_error = true;
            break;
        }
    }

    close(pipefd[0]);

    int status = 0;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            return "";
        }
    }

    if (read_error || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return "";
    }

    return output;
}
```