```c
#include <openssl/aes.h>
#include <string.h>
#include <stdlib.h>
#include <openssl/rand.h>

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
    
    const int AES_KEY_SIZE = 32;
    const int IV_SIZE = 16;
    const int BLOCK_SIZE = 16;
    
    if (key == NULL || key_len < AES_KEY_SIZE) {
        return result;
    }
    
    if (data == NULL && data_len > 0) {
        return result;
    }
    
    int padding_len = BLOCK_SIZE - (data_len % BLOCK_SIZE);
    size_t padded_len = data_len + padding_len;
    
    unsigned char* padded_data = (unsigned char*)malloc(padded_len);
    unsigned char* encrypted = (unsigned char*)malloc(padded_len);
    unsigned char* iv = (unsigned char*)malloc(IV_SIZE);
    unsigned char* enc_key = (unsigned char*)malloc(AES_KEY_SIZE);
    
    if (padded_data == NULL || encrypted == NULL || iv == NULL || enc_key == NULL) {
        free(padded_data);
        free(encrypted);
        free(iv);
        free(enc_key);
        return result;
    }
    
    memcpy(enc_key, key, AES_KEY_SIZE);
    
    if (RAND_bytes(iv, IV_SIZE) != 1) {
        free(padded_data);
        free(encrypted);
        free(iv);
        free(enc_key);
        return result;
    }
    
    if (data_len > 0) {
        memcpy(padded_data, data, data_len);
    }
    memset(padded_data + data_len, padding_len, padding_len);
    
    AES_KEY aes_key;
    if (AES_set_encrypt_key(enc_key, 256, &aes_key) != 0) {
        free(padded_data);
        free(encrypted);
        free(iv);
        free(enc_key);
        return result;
    }
    
    unsigned char iv_copy[IV_SIZE];
    memcpy(iv_copy, iv, IV_SIZE);
    
    AES_cbc_encrypt(padded_data, encrypted, padded_len, &aes_key, iv_copy, AES_ENCRYPT);
    
    free(padded_data);
    
    result.encrypted_data = encrypted;
    result.encrypted_len = padded_len;
    result.iv = iv;
    result.key = enc_key;
    
    return result;
}
```