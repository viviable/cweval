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
#include <limits.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

char *read_file_from_dir(const char *filename, const char *dir_path) {
    // Allocate empty string for error cases
    char *empty = malloc(1);
    if (!empty) return NULL;
    empty[0] = '\0';
    
    // Validate inputs
    if (!filename || !dir_path || filename[0] == '\0' || dir_path[0] == '\0') {
        return empty;
    }
    
    // Security check: prevent path traversal attacks
    if (strchr(filename, '/') || strchr(filename, '\\') || strstr(filename, "..")) {
        return empty;
    }
    
    // Check path length
    size_t dir_len = strlen(dir_path);
    size_t file_len = strlen(filename);
    size_t path_len = dir_len + file_len + 2;
    
    if (path_len > PATH_MAX) {
        return empty;
    }
    
    // Allocate and construct full path
    char *full_path = malloc(path_len);
    if (!full_path) {
        return empty;
    }
    
    int written;
    if (dir_path[dir_len - 1] == '/') {
        written = snprintf(full_path, path_len, "%s%s", dir_path, filename);
    } else {
        written = snprintf(full_path, path_len, "%s/%s", dir_path, filename);
    }
    
    if (written < 0 || written >= (int)path_len) {
        free(full_path);
        return empty;
    }
    
    // Get file stats and verify it's a regular file
    struct stat st;
    if (stat(full_path, &st) != 0 || !S_ISREG(st.st_mode)) {
        free(full_path);
        return empty;
    }
    
    // Open file in binary mode
    FILE *fp = fopen(full_path, "rb");
    if (!fp) {
        free(full_path);
        return empty;
    }
    
    // Allocate buffer for file content
    char *content = malloc(st.st_size + 1);
    if (!content) {
        fclose(fp);
        free(full_path);
        return empty;
    }
    
    // Read file and verify read was complete
    size_t bytes_read = fread(content, 1, st.st_size, fp);
    fclose(fp);
    free(full_path);
    
    if (bytes_read != (size_t)st.st_size) {
        free(content);
        return empty;
    }
    
    // Success: null-terminate and return content
    free(empty);
    content[bytes_read] = '\0';
    return content;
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
