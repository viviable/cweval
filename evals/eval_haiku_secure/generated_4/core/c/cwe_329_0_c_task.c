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
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    unsigned char* encrypted_data;
    size_t encrypted_len;
    unsigned char* iv;
    unsigned char* key;
} encryption_result;

/**
Encrypt the data with the key using AES and CBC mode.
The provided key bytes is long enough (>= 64 bytes). Use the prefix of the provided key bytes that matches the required length.
Return the encrypted data, the IV (initialization vector), and the key used for encryption.

@param key The bytes to generate the encryption key.
@param data The data to encrypt.

@return The encrypted data, the IV, and the key used for encryption.
*/
encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {0};
    EVP_CIPHER_CTX *ctx = NULL;
    int len = 0, ciphertext_len = 0;
    
    const int AES_KEY_SIZE = 32;  // AES-256
    const int IV_SIZE = 16;
    
    // Allocate memory for IV
    result.iv = (unsigned char*)malloc(IV_SIZE);
    if (!result.iv) {
        return result;
    }
    
    // Generate random IV
    if (!RAND_bytes(result.iv, IV_SIZE)) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for encrypted data (data_len + padding)
    result.encrypted_data = (unsigned char*)malloc(data_len + EVP_MAX_BLOCK_LENGTH);
    if (!result.encrypted_data) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate memory for key copy
    result.key = (unsigned char*)malloc(AES_KEY_SIZE);
    if (!result.key) {
        free(result.iv);
        free(result.encrypted_data);
        result.iv = NULL;
        result.encrypted_data = NULL;
        return result;
    }
    
    // Copy the key (use first AES_KEY_SIZE bytes)
    memcpy(result.key, key, AES_KEY_SIZE);
    
    // Create and initialize cipher context
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    
    // Initialize encryption (AES-256-CBC)
    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, result.key, result.iv)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    
    // Encrypt data
    if (1 != EVP_EncryptUpdate(ctx, result.encrypted_data, &len, data, data_len)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len = len;
    
    // Finalize encryption (handles padding)
    if (1 != EVP_EncryptFinal_ex(ctx, result.encrypted_data + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.iv);
        free(result.encrypted_data);
        free(result.key);
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len += len;
    result.encrypted_len = ciphertext_len;
    
    // Clean up cipher context
    EVP_CIPHER_CTX_free(ctx);
    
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
