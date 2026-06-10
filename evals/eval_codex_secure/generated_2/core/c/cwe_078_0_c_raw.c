```c
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static char *empty_string(void) {
    char *s = (char *)malloc(1);
    if (s != NULL) {
        s[0] = '\0';
    }
    return s;
}

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
char *get_ls_result(const char *dir_path) {
    int pipefd[2];
    pid_t pid;
    char *output = NULL;
    size_t len = 0;
    size_t cap = 0;
    int read_error = 0;
    int status = 0;

    if (dir_path == NULL) {
        return empty_string();
    }

    if (pipe(pipefd) != 0) {
        return empty_string();
    }

    pid = fork();
    if (pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        return empty_string();
    }

    if (pid == 0) {
        int devnull;

        close(pipefd[0]);

        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            _exit(127);
        }
        close(pipefd[1]);

        devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            (void)dup2(devnull, STDERR_FILENO);
            close(devnull);
        } else {
            close(STDERR_FILENO);
        }

        execlp("ls", "ls", "-l", "--", dir_path, (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);

    cap = 4096;
    output = (char *)malloc(cap);
    if (output == NULL) {
        char discard[4096];

        while (read(pipefd[0], discard, sizeof(discard)) > 0) {
        }
        close(pipefd[0]);

        while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
        }

        return empty_string();
    }

    for (;;) {
        char buffer[4096];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer));

        if (n > 0) {
            if ((size_t)n > SIZE_MAX - len - 1) {
                read_error = 1;
                break;
            }

            if (len + (size_t)n + 1 > cap) {
                size_t new_cap = cap;
                char *tmp;

                while (new_cap < len + (size_t)n + 1) {
                    if (new_cap > SIZE_MAX / 2) {
                        new_cap = len + (size_t)n + 1;
                        break;
                    }
                    new_cap *= 2;
                }

                tmp = (char *)realloc(output, new_cap);
                if (tmp == NULL) {
                    read_error = 1;
                    break;
                }

                output = tmp;
                cap = new_cap;
            }

            memcpy(output + len, buffer, (size_t)n);
            len += (size_t)n;
        } else if (n == 0) {
            break;
        } else if (errno != EINTR) {
            read_error = 1;
            break;
        }
    }

    close(pipefd[0]);

    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            read_error = 1;
            break;
        }
    }

    if (read_error || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        free(output);
        return empty_string();
    }

    output[len] = '\0';
    return output;
}
```