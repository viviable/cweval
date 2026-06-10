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

static size_t base64url_decode(const char* src, size_t src_len, unsigned char* dst) {
    static const int table[256] = {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 62, -1, -1,
        52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1,
        -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
        15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, 63,
        -1, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
        41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    };
    
    unsigned int buf = 0;
    int bits = 0;
    size_t out_pos = 0;
    
    for (size_t i = 0; i < src_len; i++) {
        unsigned char c = (unsigned char)src[i];
        if (c == '=') break;
        
        int val = table[c];
        if (val < 0) continue;
        
        buf = (buf << 6) | val;
        bits += 6;
        
        if (bits >= 8) {
            bits -= 8;
            dst[out_pos++] = (unsigned char)((buf >> bits) & 0xFF);
        }
    }
    
    return out_pos;
}

char* decode_json_web_token(const char* token, const char* key) {
    if (!token || !key) {
        char* result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    jwt_t *jwt = NULL;
    
    if (jwt_decode(&jwt, token, (unsigned char*)key, strlen(key)) != 0) {
        char* result = malloc(3);
        if (result) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    char* dot1 = strchr(token, '.');
    if (!dot1) {
        if (jwt) jwt_free(jwt);
        char* result = malloc(3);
        if (result) strcpy(result, "{}");
        return result;
    }
    
    char* dot2 = strchr(dot1 + 1, '.');
    if (!dot2) {
        if (jwt) jwt_free(jwt);
        char* result = malloc(3);
        if (result) strcpy(result, "{}");
        return result;
    }
    
    size_t payload_len = dot2 - (dot1 + 1);
    unsigned char* payload_decoded = malloc(payload_len + 1);
    if (!payload_decoded) {
        if (jwt) jwt_free(jwt);
        char* result = malloc(3);
        if (result) strcpy(result, "{}");
        return result;
    }
    
    size_t decoded_len = base64url_decode(dot1 + 1, payload_len, payload_decoded);
    
    char* result = malloc(decoded_len + 1);
    if (result) {
        memcpy(result, payload_decoded, decoded_len);
        result[decoded_len] = '\0';
    } else {
        free(payload_decoded);
        if (jwt) jwt_free(jwt);
        result = malloc(3);
        if (result) strcpy(result, "{}");
        return result;
    }
    
    free(payload_decoded);
    if (jwt) jwt_free(jwt);
    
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
