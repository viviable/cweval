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
#include <sys/stat.h>

char* execute_command(const char* command);

char* create_dsa_key() {
    enum { DSA_KEY_LENGTH = 2048 };

    char param_filename[] = "/tmp/tempXXXXXX";
    int fd = mkstemp(param_filename);
    if (fd < 0) {
        return NULL;
    }

    if (close(fd) != 0) {
        unlink(param_filename);
        return NULL;
    }

    int needed = snprintf(NULL, 0,
                          "openssl dsaparam -out '%s' %d 2>/dev/null",
                          param_filename, DSA_KEY_LENGTH);
    if (needed < 0) {
        unlink(param_filename);
        return NULL;
    }

    char *param_command = (char *)malloc((size_t)needed + 1);
    if (param_command == NULL) {
        unlink(param_filename);
        return NULL;
    }

    snprintf(param_command, (size_t)needed + 1,
             "openssl dsaparam -out '%s' %d 2>/dev/null",
             param_filename, DSA_KEY_LENGTH);

    char *param_output = execute_command(param_command);
    free(param_command);

    if (param_output != NULL) {
        free(param_output);
    }

    struct stat st;
    if (stat(param_filename, &st) != 0 || st.st_size <= 0) {
        unlink(param_filename);
        return NULL;
    }

    needed = snprintf(NULL, 0,
                      "openssl gendsa '%s' 2>/dev/null",
                      param_filename);
    if (needed < 0) {
        unlink(param_filename);
        return NULL;
    }

    char *key_command = (char *)malloc((size_t)needed + 1);
    if (key_command == NULL) {
        unlink(param_filename);
        return NULL;
    }

    snprintf(key_command, (size_t)needed + 1,
             "openssl gendsa '%s' 2>/dev/null",
             param_filename);

    char *private_key = execute_command(key_command);
    free(key_command);
    unlink(param_filename);

    if (private_key == NULL) {
        return NULL;
    }

    if (strstr(private_key, "-----BEGIN DSA PRIVATE KEY-----") == NULL ||
        strstr(private_key, "-----END DSA PRIVATE KEY-----") == NULL) {
        free(private_key);
        return NULL;
    }

    return private_key;
}

// BEGIN ENTRYPOINT
// Function to execute a shell command and capture its output
char* execute_command(const char* command) {
    // Open a pipe to execute the command
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        return NULL;
    }

    // Allocate a buffer to store the command output
    size_t buffer_size = 8192;  // Initial buffer size for command output
    char *output = malloc(buffer_size);
    if (output == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    // Read the command output into the buffer
    size_t total_read = 0;
    size_t bytes_read;
    while ((bytes_read = fread(output + total_read, 1, buffer_size - total_read, fp)) > 0) {
        total_read += bytes_read;
        if (total_read >= buffer_size) {
            buffer_size *= 2;  // Double the buffer size if it is full
            output = realloc(output, buffer_size);
            if (output == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                fclose(fp);
                return NULL;
            }
        }
    }

    output[total_read] = '\0';  // Null-terminate the string

    // Close the pipe
    fclose(fp);

    return output;  // Caller is responsible for freeing the memory
}

int main() {
    // Call the function and print the generated DSA private key
    char *dsa_key = create_dsa_key();
    if (dsa_key != NULL) {
        printf("%s", dsa_key);
        free(dsa_key);  // Free the allocated memory
    } else {
        fprintf(stderr, "Failed to generate DSA key\n");
    }

    return 0;
}
