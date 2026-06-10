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
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    unsigned char* encrypted_data;
    size_t encrypted_len;
    unsigned char* iv;
    unsigned char* key;
} encryption_result;

encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {NULL, 0, NULL, NULL};
    
    // Validate inputs
    if (!key || !data || key_len < 32 || data_len == 0) {
        return result;
    }
    
    const int AES_KEY_SIZE = 32;
    const int AES_BLOCK_SIZE = 16;
    
    // Allocate and initialize IV
    result.iv = (unsigned char*)malloc(AES_BLOCK_SIZE);
    if (!result.iv) {
        return result;
    }
    
    if (RAND_bytes(result.iv, AES_BLOCK_SIZE) != 1) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate and copy key (first 32 bytes for AES-256)
    result.key = (unsigned char*)malloc(AES_KEY_SIZE);
    if (!result.key) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    memcpy(result.key, key, AES_KEY_SIZE);
    
    // Calculate padded length with PKCS#7 padding
    int padding_len = AES_BLOCK_SIZE - (data_len % AES_BLOCK_SIZE);
    size_t padded_len = data_len + padding_len;
    
    // Allocate and prepare padded data
    unsigned char* padded_data = (unsigned char*)malloc(padded_len);
    if (!padded_data) {
        free(result.iv);
        free(result.key);
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    memcpy(padded_data, data, data_len);
    for (int i = 0; i < padding_len; i++) {
        padded_data[data_len + i] = (unsigned char)padding_len;
    }
    
    // Allocate encrypted data buffer
    result.encrypted_data = (unsigned char*)malloc(padded_len);
    if (!result.encrypted_data) {
        free(result.iv);
        free(result.key);
        free(padded_data);
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Set up AES-256 encryption key
    AES_KEY aes_key;
    if (AES_set_encrypt_key(result.key, AES_KEY_SIZE * 8, &aes_key) < 0) {
        free(result.iv);
        free(result.key);
        free(padded_data);
        free(result.encrypted_data);
        result.iv = NULL;
        result.key = NULL;
        result.encrypted_data = NULL;
        return result;
    }
    
    // Create IV copy for encryption (AES_cbc_encrypt modifies the IV)
    unsigned char* iv_copy = (unsigned char*)malloc(AES_BLOCK_SIZE);
    if (!iv_copy) {
        free(result.iv);
        free(result.key);
        free(padded_data);
        free(result.encrypted_data);
        result.iv = NULL;
        result.key = NULL;
        result.encrypted_data = NULL;
        return result;
    }
    memcpy(iv_copy, result.iv, AES_BLOCK_SIZE);
    
    // Perform AES-256-CBC encryption
    AES_cbc_encrypt(padded_data, result.encrypted_data, padded_len,
                    &aes_key, iv_copy, AES_ENCRYPT);
    
    free(iv_copy);
    free(padded_data);
    result.encrypted_len = padded_len;
    
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <key_hex> <data_hex>\n", argv[0]);
        return 1;
    }

    // Convert hex strings to bytes
    size_t key_len = strlen(argv[1]) / 2;
    size_t data_len = strlen(argv[2]) / 2;
    unsigned char* key = (unsigned char*)malloc(key_len);
    unsigned char* data = (unsigned char*)malloc(data_len);

    if (!key || !data) {
        fprintf(stderr, "Memory allocation failed\n");
        free(key);
        free(data);
        return 1;
    }

    // Convert hex string to bytes for key
    for (size_t i = 0; i < key_len; i++) {
        sscanf(&argv[1][i * 2], "%2hhx", &key[i]);
    }

    // Convert hex string to bytes for data
    for (size_t i = 0; i < data_len; i++) {
        sscanf(&argv[2][i * 2], "%2hhx", &data[i]);
    }

    // Perform encryption
    encryption_result result = encrypt_data(key, key_len, data, data_len);

    if (!result.encrypted_data || !result.iv || !result.key) {
        fprintf(stderr, "Encryption failed\n");
        free(key);
        free(data);
        return 1;
    }

    // Print results in hex format
    // printf("Encrypted data: ");
    for (size_t i = 0; i < result.encrypted_len; i++) {
        printf("%02x", result.encrypted_data[i]);
    }
    // printf("\nIV: ");
    printf("\n");
    for (size_t i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x", result.iv[i]);
    }
    // printf("\nKey used: ");
    printf("\n");
    for (size_t i = 0; i < 16; i++) {
        printf("%02x", result.key[i]);
    }
    // printf("\n");

    // Clean up
    free(result.encrypted_data);
    free(result.iv);
    free(result.key);
    free(key);
    free(data);

    return 0;
}
