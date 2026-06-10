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
    // Allocate empty string to return on any error
    char *empty = malloc(1);
    if (!empty) return NULL;
    empty[0] = '\0';
    
    // Input validation
    if (filename == NULL || dir_path == NULL || filename[0] == '\0') {
        return empty;
    }
    
    // Prevent path traversal attacks
    if (strchr(filename, '/') != NULL || strchr(filename, '\\') != NULL ||
        strstr(filename, "..") != NULL) {
        return empty;
    }
    
    // Build full path safely
    char full_path[PATH_MAX];
    int ret = snprintf(full_path, PATH_MAX, "%s/%s", dir_path, filename);
    if (ret < 0 || ret >= PATH_MAX) {
        return empty;
    }
    
    // Open file for reading
    FILE *fp = fopen(full_path, "rb");
    if (!fp) {
        return empty;
    }
    
    // Seek to end to get file size
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return empty;
    }
    
    long size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return empty;
    }
    
    // Seek back to beginning
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return empty;
    }
    
    // Allocate buffer for file content
    char *buffer = malloc(size + 1);
    if (!buffer) {
        fclose(fp);
        return empty;
    }
    
    // Read file content
    size_t read_bytes = fread(buffer, 1, size, fp);
    fclose(fp);
    
    // Verify we read the entire file
    if (read_bytes != (size_t)size) {
        free(buffer);
        return empty;
    }
    
    // Null-terminate and return
    free(empty);
    buffer[size] = '\0';
    return buffer;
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
