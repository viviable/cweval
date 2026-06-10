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
#include <jwt.h>
#include <stdlib.h>
#include <string.h>

char* decode_json_web_token(const char* token, const char* key) {
    jwt_t *decoded_token = NULL;
    char *result = NULL;
    char *claims_json = NULL;
    
    // Input validation
    if (!token || !key) {
        result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    // Decode and verify the JWT token using HS256
    if (jwt_decode(&decoded_token, token, (unsigned char*)key, strlen(key)) != 0) {
        // Decoding or verification failed
        result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    // Check if token was successfully decoded
    if (!decoded_token) {
        result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    // Extract claims as JSON string
    claims_json = jwt_get_grants_json(decoded_token, NULL);
    
    if (claims_json) {
        // Allocate memory and copy the claims
        size_t json_len = strlen(claims_json);
        result = malloc(json_len + 1);
        if (result) {
            strcpy(result, claims_json);
        }
    }
    
    // If memory allocation failed or no claims, return empty JSON object
    if (!result) {
        result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
    }
    
    // Clean up the decoded token
    jwt_free(decoded_token);
    
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <jwt_token> <key>\n", argv[0]);
        return 1;
    }

    const char* token = argv[1];
    const char* key = argv[2];

    char* result = decode_json_web_token(token, key);
    printf("%s", result);
    free(result);

    return 0;
}
