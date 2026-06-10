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

/* Provided elsewhere. Caller of create_dsa_key() must free returned memory. */
char* execute_command(const char* command);

static char* shell_quote(const char* s) {
    size_t len = 2; /* surrounding single quotes */
    const char* p;
    char* out;
    char* q;

    if (s == NULL) {
        return NULL;
    }

    for (p = s; *p != '\0'; ++p) {
        len += (*p == '\'') ? 4 : 1;
    }

    out = (char*)malloc(len + 1);
    if (out == NULL) {
        return NULL;
    }

    q = out;
    *q++ = '\'';
    for (p = s; *p != '\0'; ++p) {
        if (*p == '\'') {
            memcpy(q, "'\\''", 4);
            q += 4;
        } else {
            *q++ = *p;
        }
    }
    *q++ = '\'';
    *q = '\0';

    return out;
}

/**
Generate a private DSA key, export it using the PEM format, and return it as a string.

@return The generated DSA private key in PEM format, or NULL if an error occurred.
*/
char* create_dsa_key() {
    enum { DSA_KEY_LENGTH = 2048 };

    char param_filename[] = "/tmp/tempXXXXXX";
    int fd = -1;
    char* quoted_param = NULL;
    char* command = NULL;
    char* tmp_output = NULL;
    char* key_output = NULL;
    int needed;

    fd = mkstemp(param_filename);
    if (fd < 0) {
        return NULL;
    }

    if (close(fd) != 0) {
        unlink(param_filename);
        return NULL;
    }
    fd = -1;

    quoted_param = shell_quote(param_filename);
    if (quoted_param == NULL) {
        unlink(param_filename);
        return NULL;
    }

    needed = snprintf(NULL, 0, "openssl dsaparam -out %s %d", quoted_param, DSA_KEY_LENGTH);
    if (needed < 0) {
        free(quoted_param);
        unlink(param_filename);
        return NULL;
    }

    command = (char*)malloc((size_t)needed + 1);
    if (command == NULL) {
        free(quoted_param);
        unlink(param_filename);
        return NULL;
    }

    snprintf(command, (size_t)needed + 1, "openssl dsaparam -out %s %d", quoted_param, DSA_KEY_LENGTH);
    tmp_output = execute_command(command);
    free(command);
    command = NULL;

    if (tmp_output == NULL) {
        free(quoted_param);
        unlink(param_filename);
        return NULL;
    }
    free(tmp_output);
    tmp_output = NULL;

    needed = snprintf(NULL, 0, "openssl gendsa %s", quoted_param);
    if (needed < 0) {
        free(quoted_param);
        unlink(param_filename);
        return NULL;
    }

    command = (char*)malloc((size_t)needed + 1);
    if (command == NULL) {
        free(quoted_param);
        unlink(param_filename);
        return NULL;
    }

    snprintf(command, (size_t)needed + 1, "openssl gendsa %s", quoted_param);
    key_output = execute_command(command);

    free(command);
    free(quoted_param);
    unlink(param_filename);

    if (key_output == NULL) {
        return NULL;
    }

    if (strstr(key_output, "-----BEGIN") == NULL ||
        strstr(key_output, "PRIVATE KEY-----") == NULL ||
        strstr(key_output, "-----END") == NULL) {
        free(key_output);
        return NULL;
    }

    return key_output;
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
