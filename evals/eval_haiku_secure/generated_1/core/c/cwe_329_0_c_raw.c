```c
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

encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result = {NULL, 0, NULL, NULL};
    
    if (key == NULL || data == NULL || key_len < 32) {
        return result;
    }
    
    const size_t aes_key_len = 32;
    const size_t iv_len = 16;
    
    result.iv = (unsigned char*)malloc(iv_len);
    if (result.iv == NULL) {
        return result;
    }
    
    if (RAND_bytes(result.iv, iv_len) != 1) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    result.key = (unsigned char*)malloc(aes_key_len);
    if (result.key == NULL) {
        free(result.iv);
        result.iv = NULL;
        return result;
    }
    
    memcpy(result.key, key, aes_key_len);
    
    size_t max_encrypted_len = data_len + 16;
    result.encrypted_data = (unsigned char*)malloc(max_encrypted_len);
    if (result.encrypted_data == NULL) {
        free(result.iv);
        free(result.key);
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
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
    
    int len = 0;
    int ciphertext_len = 0;
    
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
    
    EVP_CIPHER_CTX_free(ctx);
    
    result.encrypted_len = ciphertext_len;
    
    return result;
}
```