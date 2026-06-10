```c
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
char *get_ls_result(const char *dir_path) {
    int pipefd[2] = {-1, -1};
    pid_t pid;
    char *result = NULL;
    size_t len = 0;
    size_t cap = 0;
    int status = 0;
    int read_error = 0;

    char *empty = (char *)malloc(1);
    if (empty == NULL) {
        return NULL;
    }
    empty[0] = '\0';

    if (dir_path == NULL || pipe(pipefd) != 0) {
        return empty;
    }

    pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return empty;
    }

    if (pid == 0) {
        int devnull;

        close(pipefd[0]);

        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            _exit(127);
        }
        close(pipefd[1]);

        devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            dup2(devnull, STDERR_FILENO);
            close(devnull);
        }

        if (chdir(dir_path) != 0) {
            _exit(127);
        }

        execl("/bin/ls", "ls", "-l", (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);
    pipefd[1] = -1;

    cap = 4096;
    result = (char *)malloc(cap);
    if (result == NULL) {
        close(pipefd[0]);
        kill(pid, SIGTERM);
        while (waitpid(pid, &status, 0) == -1 && errno == EINTR) {
        }
        return empty;
    }
    result[0] = '\0';

    for (;;) {
        char buffer[4096];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer));

        if (n > 0) {
            if ((size_t)n > ((size_t)-1) - len - 1) {
                read_error = 1;
                break;
            }

            if (len + (size_t)n + 1 > cap) {
                size_t new_cap = cap;
                char *new_result;

                while (new_cap < len + (size_t)n + 1) {
                    if (new_cap > ((size_t)-1) / 2) {
                        new_cap = len + (size_t)n + 1;
                        break;
                    }
                    new_cap *= 2;
                }

                new_result = (char *)realloc(result, new_cap);
                if (new_result == NULL) {
                    read_error = 1;
                    break;
                }

                result = new_result;
                cap = new_cap;
            }

            memcpy(result + len, buffer, (size_t)n);
            len += (size_t)n;
            result[len] = '\0';
        } else if (n == 0) {
            break;
        } else if (errno != EINTR) {
            read_error = 1;
            break;
        }
    }

    close(pipefd[0]);

    if (read_error) {
        kill(pid, SIGTERM);
    }

    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            free(result);
            return empty;
        }
    }

    if (read_error || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        free(result);
        return empty;
    }

    free(empty);
    return result;
}
```