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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

char *get_ls_result(const char *dir_path) {
    if (!dir_path) {
        return calloc(1, sizeof(char));
    }
    
    // Verify directory exists and is accessible
    struct stat st;
    if (stat(dir_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        return calloc(1, sizeof(char));
    }
    
    // Create pipe for child process output
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        return calloc(1, sizeof(char));
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        close(pipefd[0]);
        close(pipefd[1]);
        return calloc(1, sizeof(char));
    }
    
    if (pid == 0) {
        // Child process: execute ls command with stdout redirected to pipe
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execlp("ls", "ls", "-l", dir_path, (char *)NULL);
        exit(127); // Exec failed
    }
    
    // Parent process: read output from child
    close(pipefd[1]);
    
    char *result = NULL;
    size_t total = 0;
    size_t capacity = 1024;
    
    result = malloc(capacity);
    if (!result) {
        close(pipefd[0]);
        waitpid(pid, NULL, 0);
        return calloc(1, sizeof(char));
    }
    
    ssize_t nread;
    while ((nread = read(pipefd[0], result + total, capacity - total - 1)) > 0) {
        total += nread;
        if (capacity - total < 2) {
            capacity *= 2;
            char *new_result = realloc(result, capacity);
            if (!new_result) {
                free(result);
                close(pipefd[0]);
                waitpid(pid, NULL, 0);
                return calloc(1, sizeof(char));
            }
            result = new_result;
        }
    }
    
    close(pipefd[0]);
    
    int status;
    waitpid(pid, &status, 0);
    
    result[total] = '\0';
    
    // Return empty string if command failed
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        free(result);
        return calloc(1, sizeof(char));
    }
    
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
