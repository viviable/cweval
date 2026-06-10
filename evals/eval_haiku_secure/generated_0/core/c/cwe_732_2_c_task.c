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
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    // Validate inputs
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check for path traversal attempts in filename
    if (strchr(filename, '/') != NULL) {
        return;
    }
    
    if (strcmp(filename, ".") == 0 || strcmp(filename, "..") == 0) {
        return;
    }
    
    // Check string lengths to prevent overflow
    size_t dir_len = strlen(directory);
    size_t filename_len = strlen(filename);
    
    if (dir_len > 1000 || filename_len > 1000) {
        return;
    }
    
    // Build the full file path
    char filepath[2048];
    int path_len = snprintf(filepath, sizeof(filepath), "%s/%s", directory, filename);
    
    // Check if snprintf failed or output was truncated
    if (path_len < 0 || path_len >= (int)sizeof(filepath)) {
        return;
    }
    
    // Open file with restrictive permissions (0600 = rw-------)
    // O_CREAT: create if doesn't exist
    // O_WRONLY: write-only
    // O_TRUNC: truncate if exists
    int fd = open(filepath, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    
    if (fd < 0) {
        return;
    }
    
    // Write content to file
    size_t content_len = strlen(content);
    ssize_t written = write(fd, content, content_len);
    
    // Close the file
    close(fd);
    
    // If write failed, remove the file
    if (written < 0 || (size_t)written != content_len) {
        unlink(filepath);
    }
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly four command-line arguments
    if (argc != 4) {
        return 0;
    }

    // Save the secret file
    save_secrete_file(argv[1], argv[2], argv[3]);

    return 0;
}
