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

encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {0};
    EVP_CIPHER_CTX *ctx = NULL;
    unsigned char iv[16];
    unsigned char aes_key[32];
    unsigned char* ciphertext = NULL;
    unsigned char* return_iv = NULL;
    unsigned char* return_key = NULL;
    int len = 0;
    int ciphertext_len = 0;

    if (!key || key_len < 32 || !data) {
        return result;
    }

    // Use 256-bit AES key (32 bytes from the provided key)
    memcpy(aes_key, key, 32);

    // Generate a random 16-byte IV
    if (RAND_bytes(iv, 16) != 1) {
        return result;
    }

    // Allocate memory for encrypted data (data_len + 16 for padding)
    int max_ciphertext_len = data_len + 16;
    ciphertext = (unsigned char*)malloc(max_ciphertext_len);
    if (!ciphertext) {
        return result;
    }

    // Create and initialize cipher context
    ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        free(ciphertext);
        return result;
    }

    // Initialize encryption with AES-256-CBC
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, aes_key, iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }

    // Encrypt data
    if (EVP_EncryptUpdate(ctx, ciphertext, &len, data, data_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }
    ciphertext_len = len;

    // Finalize encryption (applies PKCS7 padding)
    if (EVP_EncryptFinal_ex(ctx, ciphertext + len, &len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(ciphertext);
        return result;
    }
    ciphertext_len += len;

    // Allocate and copy IV and key for return
    return_iv = (unsigned char*)malloc(16);
    return_key = (unsigned char*)malloc(32);

    if (!return_iv || !return_key) {
        free(ciphertext);
        free(return_iv);
        free(return_key);
        EVP_CIPHER_CTX_free(ctx);
        return result;
    }

    memcpy(return_iv, iv, 16);
    memcpy(return_key, aes_key, 32);

    result.encrypted_data = ciphertext;
    result.encrypted_len = ciphertext_len;
    result.iv = return_iv;
    result.key = return_key;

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
