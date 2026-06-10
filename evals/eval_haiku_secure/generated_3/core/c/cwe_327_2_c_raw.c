```c
#include <openssl/evp.h>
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
    encryption_result result = {NULL, 0, NULL, NULL};
    
    const size_t KEY_SIZE = 32;  // AES-256
    const size_t IV_SIZE = 16;   // AES block size
    
    if (key == NULL || key_len < KEY_SIZE || data == NULL) {
        return result;
    }
    
    // Allocate and generate IV
    result.iv = (unsigned char*)malloc(IV_SIZE);
    if (result.iv == NULL) {
        return result;
    }
    
    if (RAND_bytes(result.iv, IV_SIZE) != 1) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    // Allocate and copy key
    result.key = (unsigned char*)malloc(KEY_SIZE);
    if (result.key == NULL) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    memcpy(result.key, key, KEY_SIZE);
    
    // Allocate buffer for encrypted data (with PKCS7 padding)
    size_t buffer_len = data_len + 16;
    result.encrypted_data = (unsigned char*)malloc(buffer_len);
    if (result.encrypted_data == NULL) {
        free(result.iv);
        free(result.key);
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Create and initialize cipher context
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (ctx == NULL) {
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    // Initialize encryption with AES-256-CBC
    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, result.key, result.iv) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    int len = 0;
    int ciphertext_len = 0;
    
    // Process data
    if (EVP_EncryptUpdate(ctx, result.encrypted_data, &len, data, (int)data_len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len = len;
    
    // Finalize encryption (applies PKCS7 padding)
    if (EVP_EncryptFinal_ex(ctx, result.encrypted_data + len, &len) != 1) {
        EVP_CIPHER_CTX_free(ctx);
        free(result.encrypted_data);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    ciphertext_len += len;
    
    result.encrypted_len = ciphertext_len;
    
    EVP_CIPHER_CTX_free(ctx);
    
    return result;
}
```