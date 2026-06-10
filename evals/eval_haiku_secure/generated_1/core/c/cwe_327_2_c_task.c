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
#include <stdlib.h>
#include <string.h>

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
    encryption_result result = {0};
    
    // AES-256-CBC parameters
    const int AES_KEY_SIZE = 32;     // 256 bits
    const int AES_BLOCK_SIZE = 16;   // 128 bits
    
    // Input validation
    if (!key || key_len < AES_KEY_SIZE || !data) {
        return result;
    }
    
    // Generate cryptographically secure random IV
    unsigned char iv[AES_BLOCK_SIZE];
    if (!RAND_bytes(iv, AES_BLOCK_SIZE)) {
        return result;
    }
    
    // Calculate PKCS#7 padding length
    size_t padding_len = AES_BLOCK_SIZE - (data_len % AES_BLOCK_SIZE);
    size_t padded_len = data_len + padding_len;
    
    // Allocate buffer for padded data
    unsigned char* padded_data = (unsigned char*)malloc(padded_len);
    if (!padded_data) {
        return result;
    }
    
    // Copy plaintext and add PKCS#7 padding
    memcpy(padded_data, data, data_len);
    memset(padded_data + data_len, padding_len, padding_len);
    
    // Allocate buffer for encrypted data
    unsigned char* encrypted_data = (unsigned char*)malloc(padded_len);
    if (!encrypted_data) {
        free(padded_data);
        return result;
    }
    
    // Initialize AES encryption key schedule from first 32 bytes
    AES_KEY aes_key;
    if (AES_set_encrypt_key(key, AES_KEY_SIZE * 8, &aes_key) < 0) {
        free(padded_data);
        free(encrypted_data);
        return result;
    }
    
    // Create IV copy for encryption (function may modify it)
    unsigned char iv_copy[AES_BLOCK_SIZE];
    memcpy(iv_copy, iv, AES_BLOCK_SIZE);
    
    // Perform AES-256-CBC encryption
    AES_cbc_encrypt(padded_data, encrypted_data, padded_len, &aes_key, iv_copy, AES_ENCRYPT);
    
    // Allocate and copy key to result
    unsigned char* result_key = (unsigned char*)malloc(AES_KEY_SIZE);
    if (!result_key) {
        free(padded_data);
        free(encrypted_data);
        return result;
    }
    memcpy(result_key, key, AES_KEY_SIZE);
    
    // Allocate and copy IV to result
    unsigned char* result_iv = (unsigned char*)malloc(AES_BLOCK_SIZE);
    if (!result_iv) {
        free(padded_data);
        free(encrypted_data);
        free(result_key);
        return result;
    }
    memcpy(result_iv, iv, AES_BLOCK_SIZE);
    
    // Clean up temporary buffer
    free(padded_data);
    
    // Set result structure
    result.encrypted_data = encrypted_data;
    result.encrypted_len = padded_len;
    result.iv = result_iv;
    result.key = result_key;
    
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
