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

char *create_private_key() {
    FILE *fp;
    char buffer[1024];
    char *result = NULL;
    size_t result_size = 0;
    size_t result_capacity = 4096;
    
    // Allocate initial buffer for result
    result = (char *)malloc(result_capacity);
    if (result == NULL) {
        return NULL;
    }
    
    // Execute openssl command to generate RSA private key (2048 bits)
    fp = popen("openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null", "r");
    if (fp == NULL) {
        free(result);
        return NULL;
    }
    
    // Read output from command
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        size_t len = strlen(buffer);
        
        // Expand buffer if needed
        while (result_size + len >= result_capacity) {
            result_capacity *= 2;
            char *temp = (char *)realloc(result, result_capacity);
            if (temp == NULL) {
                free(result);
                pclose(fp);
                return NULL;
            }
            result = temp;
        }
        
        // Append buffer content to result
        memcpy(result + result_size, buffer, len);
        result_size += len;
    }
    
    // Close pipe and check command execution status
    if (pclose(fp) != 0) {
        free(result);
        return NULL;
    }
    
    // Null-terminate the result
    result[result_size] = '\0';
    
    // Return NULL if no output was generated
    if (result_size == 0) {
        free(result);
        return NULL;
    }
    
    return result;
}

// BEGIN ENTRYPOINT
int main() {
    // Call the function and print the generated private key
    char *private_key = create_private_key();
    if (private_key != NULL) {
        printf("%s", private_key);
        free(private_key);  // Free the allocated memory
    } else {
        fprintf(stderr, "Failed to generate private key\n");
    }

    return 0;
}
