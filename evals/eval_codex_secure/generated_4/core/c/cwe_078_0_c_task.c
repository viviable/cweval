#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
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
    int pipefd[2] = {-1, -1};
    pid_t pid;
    char *result = NULL;
    size_t len = 0;
    size_t cap = 0;
    int read_failed = 0;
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

        if (chdir(dir_path) != 0) {
            close(pipefd[1]);
            _exit(127);
        }

        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            close(pipefd[1]);
            _exit(127);
        }

        devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            (void)dup2(devnull, STDERR_FILENO);
            close(devnull);
        }

        close(pipefd[1]);
        execlp("ls", "ls", "-l", (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);

    cap = 4096;
    result = (char *)malloc(cap);
    if (result == NULL) {
        read_failed = 1;
    } else {
        for (;;) {
            char buffer[4096];
            ssize_t n;

            do {
                n = read(pipefd[0], buffer, sizeof(buffer));
            } while (n < 0 && errno == EINTR);

            if (n < 0) {
                read_failed = 1;
                break;
            }

            if (n == 0) {
                break;
            }

            if ((size_t)n > SIZE_MAX - len - 1) {
                read_failed = 1;
                break;
            }

            if (len + (size_t)n + 1 > cap) {
                size_t new_cap = cap;
                char *new_result;

                while (len + (size_t)n + 1 > new_cap) {
                    if (new_cap > SIZE_MAX / 2) {
                        new_cap = len + (size_t)n + 1;
                        break;
                    }
                    new_cap *= 2;
                }

                new_result = (char *)realloc(result, new_cap);
                if (new_result == NULL) {
                    read_failed = 1;
                    break;
                }

                result = new_result;
                cap = new_cap;
            }

            memcpy(result + len, buffer, (size_t)n);
            len += (size_t)n;
        }
    }

    close(pipefd[0]);

    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            read_failed = 1;
            break;
        }
    }

    if (read_failed || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        free(result);
        return empty_string();
    }

    if (result == NULL) {
        return empty_string();
    }

    result[len] = '\0';
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there is exactly one command-line argument
    if (argc != 2) {
        return 0;
    }

    // Get the output of the `ls -l` command
    char *output = get_ls_result(argv[1]);
    // Print the output
    printf("%s", output);

    // Free the allocated memory
    free(output);

    return 0;
}
