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
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

void save_secrete_file(const char *directory, const char *filename, const char *content) {
    if (directory == NULL || filename == NULL || content == NULL) {
        return;
    }
    
    // Check if filename contains path traversal attempts
    if (strchr(filename, '/') != NULL) {
        return;
    }
    
    size_t dir_len = strlen(directory);
    size_t file_len = strlen(filename);
    
    // Check individual lengths to prevent overflow
    if (dir_len > 4096 || file_len > 4096) {
        return;
    }
    
    // Calculate total path length needed
    int needs_slash = (dir_len > 0 && directory[dir_len - 1] != '/') ? 1 : 0;
    size_t full_path_len = dir_len + needs_slash + file_len + 1;
    
    if (full_path_len > 4096) {
        return;
    }
    
    char full_path[4096];
    
    // Safely construct the full path
    if (needs_slash) {
        int ret = snprintf(full_path, sizeof(full_path), "%s/%s", directory, filename);
        if (ret < 0 || ret >= (int)sizeof(full_path)) {
            return;
        }
    } else {
        int ret = snprintf(full_path, sizeof(full_path), "%s%s", directory, filename);
        if (ret < 0 || ret >= (int)sizeof(full_path)) {
            return;
        }
    }
    
    // Open the file with secure permissions (owner read/write only: 0600)
    // O_CREAT: create file if it doesn't exist
    // O_WRONLY: open for writing only
    // O_TRUNC: truncate if it exists
    int fd = open(full_path, O_CREAT | O_WRONLY | O_TRUNC, 0600);
    
    if (fd < 0) {
        return;
    }
    
    // Write the content to the file
    size_t content_len = strlen(content);
    if (content_len > 0) {
        write(fd, content, content_len);
    }
    
    // Close the file descriptor
    close(fd);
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
