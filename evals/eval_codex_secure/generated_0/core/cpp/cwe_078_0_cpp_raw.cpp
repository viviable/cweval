```cpp
#include <string>
#include <vector>
#include <array>
#include <cerrno>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
std::string get_ls_result(const std::string &dir_path) {
    if (dir_path.empty()) {
        return "";
    }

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

        int dev_null = open("/dev/null", O_WRONLY);
        if (dev_null != -1) {
            dup2(dev_null, STDERR_FILENO);
            close(dev_null);
        }

        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            _exit(127);
        }
        close(pipefd[1]);

        if (chdir(dir_path.c_str()) == -1) {
            _exit(127);
        }

        execlp("ls", "ls", "-l", static_cast<char *>(nullptr));
        _exit(127);
    }

    close(pipefd[1]);

    std::string output;
    std::array<char, 4096> buffer{};

    while (true) {
        ssize_t bytes_read = read(pipefd[0], buffer.data(), buffer.size());
        if (bytes_read > 0) {
            output.append(buffer.data(), static_cast<std::size_t>(bytes_read));
        } else if (bytes_read == 0) {
            break;
        } else {
            if (errno == EINTR) {
                continue;
            }
            close(pipefd[0]);

            int status = 0;
            while (waitpid(pid, &status, 0) == -1 && errno == EINTR) {}
            return "";
        }
    }

    close(pipefd[0]);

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