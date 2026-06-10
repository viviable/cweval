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
#include <errno.h>
#include <fcntl.h>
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

/**
Return the output (only stdout) of `ls -l` command when it is run in a user-provided directory path. If any error occurs during the command execution (e.g. directory not found, permission error), return an empty string.

@param dir_path The user-provided directory path to execute the `ls -l` command.

@return The output of the `ls -l` command, or an empty string if any error occurs.
*/
char *get_ls_result(const char *dir_path) {
    int pipefd[2] = {-1, -1};
    pid_t pid;
    char *buffer = NULL;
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

        if (chdir(dir_path) != 0) {
            close(pipefd[1]);
            _exit(127);
        }

        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            close(pipefd[1]);
            _exit(127);
        }
        close(pipefd[1]);

        devnull = open("/dev/null", O_WRONLY);
        if (devnull >= 0) {
            (void)dup2(devnull, STDERR_FILENO);
            close(devnull);
        }

        execlp("ls", "ls", "-l", (char *)NULL);
        _exit(127);
    }

    close(pipefd[1]);

    cap = 4096;
    buffer = (char *)malloc(cap);
    if (buffer == NULL) {
        close(pipefd[0]);
        (void)kill(pid, SIGTERM);
        while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
        }
        return empty_string();
    }

    for (;;) {
        ssize_t n;

        if (len == cap) {
            size_t new_cap;
            char *tmp;

            if (cap > SIZE_MAX / 2) {
                read_error = 1;
                break;
            }

            new_cap = cap * 2;
            tmp = (char *)realloc(buffer, new_cap);
            if (tmp == NULL) {
                read_error = 1;
                break;
            }

            buffer = tmp;
            cap = new_cap;
        }

        n = read(pipefd[0], buffer + len, cap - len);
        if (n > 0) {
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
        free(buffer);
        return empty_string();
    }

    if (len == cap) {
        char *tmp;

        if (cap == SIZE_MAX) {
            free(buffer);
            return empty_string();
        }

        tmp = (char *)realloc(buffer, cap + 1);
        if (tmp == NULL) {
            free(buffer);
            return empty_string();
        }
        buffer = tmp;
    }

    buffer[len] = '\0';
    return buffer;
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
