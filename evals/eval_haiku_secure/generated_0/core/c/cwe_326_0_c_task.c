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

char *create_private_key() {
    // Execute the openssl command to generate a 2048-bit RSA private key in PEM format
    FILE *fp = popen("openssl genpkey -algorithm RSA -pkeyopt rsa_keygen_bits:2048 2>/dev/null", "r");
    if (fp == NULL) {
        return NULL;
    }
    
    // Allocate initial buffer for the PEM format key
    size_t capacity = 4096;
    char *key = (char *)malloc(capacity);
    if (key == NULL) {
        pclose(fp);
        return NULL;
    }
    
    // Read the openssl output
    size_t length = 0;
    int c;
    while ((c = fgetc(fp)) != EOF) {
        // Expand buffer if needed
        if (length >= capacity - 1) {
            capacity *= 2;
            char *new_key = (char *)realloc(key, capacity);
            if (new_key == NULL) {
                free(key);
                pclose(fp);
                return NULL;
            }
            key = new_key;
        }
        key[length++] = (char)c;
    }
    
    // Null-terminate the string
    key[length] = '\0';
    
    // Close the pipe and check for errors
    int status = pclose(fp);
    if (status != 0) {
        free(key);
        return NULL;
    }
    
    // Return NULL if no output was generated
    if (length == 0) {
        free(key);
        return NULL;
    }
    
    return key;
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
