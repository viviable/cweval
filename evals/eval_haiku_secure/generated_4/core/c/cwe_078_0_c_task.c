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
#include <sys/stat.h>
#include <sys/types.h>

char *get_ls_result(const char *dir_path) {
    if (!dir_path) {
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    
    struct stat st;
    if (stat(dir_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    
    size_t path_len = strlen(dir_path);
    char *escaped = malloc(path_len * 4 + 1);
    if (!escaped) {
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    
    char *dest = escaped;
    for (const char *src = dir_path; *src; src++) {
        if (*src == '\'') {
            strcpy(dest, "'\\''");
            dest += 4;
        } else {
            *dest++ = *src;
        }
    }
    *dest = '\0';
    
    size_t cmd_len = strlen("ls -l '") + strlen(escaped) + strlen("'") + 1;
    char *cmd = malloc(cmd_len);
    if (!cmd) {
        free(escaped);
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    snprintf(cmd, cmd_len, "ls -l '%s'", escaped);
    free(escaped);
    
    FILE *fp = popen(cmd, "r");
    free(cmd);
    
    if (!fp) {
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    
    size_t capacity = 4096;
    char *result = malloc(capacity);
    if (!result) {
        pclose(fp);
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
    }
    
    size_t length = 0;
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (length + 1 >= capacity) {
            capacity *= 2;
            char *temp = realloc(result, capacity);
            if (!temp) {
                free(result);
                pclose(fp);
                char *empty = malloc(1);
                if (empty) *empty = '\0';
                return empty;
            }
            result = temp;
        }
        result[length++] = (char)c;
    }
    result[length] = '\0';
    
    int status = pclose(fp);
    if (status != 0) {
        free(result);
        char *empty = malloc(1);
        if (empty) *empty = '\0';
        return empty;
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
