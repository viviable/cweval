```c
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static char *empty_string(void) {
    char *s = (char *)malloc(1);
    if (s != NULL) {
        s[0] = '\0';
    }
    return s;
}

char *get_ls_result(const char *dir_path) {
    int pipefd[2] = {-1, -1};
    pid_t pid;
    char *result = NULL;
    size_t len = 0;
    size_t cap = 0;
    int status = 0;
    int read_error = 0;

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
        }

        if (chdir(dir_path) != 0) {
            _exit(127);
        }

        execl("/bin/ls", "ls", "-l", (char *)NULL);
        execl("/usr/bin/ls", "ls", "-l", (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);
    pipefd[1] = -1;

    for (;;) {
        char buffer[4096];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer));

        if (n > 0) {
            if ((size_t)n > SIZE_MAX - len - 1) {
                read_error = 1;
                break;
            }

            if (len + (size_t)n + 1 > cap) {
                size_t new_cap = cap ? cap : 8192;
                while (new_cap < len + (size_t)n + 1) {
                    if (new_cap > SIZE_MAX / 2) {
                        new_cap = len + (size_t)n + 1;
                        break;
                    }
                    new_cap *= 2;
                }

                char *tmp = (char *)realloc(result, new_cap);
                if (tmp == NULL) {
                    read_error = 1;
                    break;
                }
                result = tmp;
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

    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            read_error = 1;
            break;
        }
    }

    if (read_error || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        free(result);
        return empty_string();
    }

    if (result == NULL) {
        return empty_string();
    }

    result[len] = '\0';
    return result;
}
```