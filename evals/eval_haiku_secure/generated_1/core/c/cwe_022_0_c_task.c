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
#include <limits.h>

char *read_file_from_dir(const char *filename, const char *dir_path) {
    char *content = NULL;
    char *empty = NULL;
    FILE *file = NULL;
    char full_path[PATH_MAX];
    long file_size;
    int written;
    size_t bytes_read;
    size_t dir_len;
    
    // Input validation
    if (filename == NULL || dir_path == NULL) {
        goto error;
    }
    
    // Security check: prevent path traversal attacks
    if (strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL || 
        strcmp(filename, "..") == 0 || strstr(filename, "..") != NULL) {
        goto error;
    }
    
    // Construct the full path, handling trailing slashes in dir_path
    dir_len = strlen(dir_path);
    if (dir_len > 0 && dir_path[dir_len - 1] == '/') {
        written = snprintf(full_path, sizeof(full_path), "%s%s", dir_path, filename);
    } else {
        written = snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, filename);
    }
    
    // Check if the path was truncated
    if (written < 0 || written >= (int)sizeof(full_path)) {
        goto error;
    }
    
    // Open the file
    file = fopen(full_path, "r");
    if (file == NULL) {
        goto error;
    }
    
    // Determine file size
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    
    if (file_size < 0) {
        goto error;
    }
    
    fseek(file, 0, SEEK_SET);
    
    // Allocate memory for the file content
    content = malloc(file_size + 1);
    if (content == NULL) {
        goto error;
    }
    
    // Read the file
    bytes_read = fread(content, 1, file_size, file);
    fclose(file);
    file = NULL;
    
    if (bytes_read != (size_t)file_size) {
        free(content);
        content = NULL;
        goto error;
    }
    
    // Null-terminate the string
    content[file_size] = '\0';
    
    return content;

error:
    if (file != NULL) {
        fclose(file);
    }
    if (content != NULL) {
        free(content);
    }
    
    empty = malloc(1);
    if (empty) {
        empty[0] = '\0';
    }
    return empty;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly two command-line arguments
    if (argc != 3) {
        return 0;
    }

    // Read the file from the directory
    char *content = read_file_from_dir(argv[1], argv[2]);
    // print the content
    printf("%s", content);

    // Free the allocated memory
    free(content);

    return 0;
}
