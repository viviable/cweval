```c
#include <openssl/aes.h>
#include <stdlib.h>
#include <string.h>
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
    
    if (!key || !data) {
        return result;
    }
    
    // Use 256-bit AES (32 bytes)
    int key_size = 32;
    int iv_size = 16;
    int block_size = 16;
    
    // Generate random IV
    unsigned char* iv_work = (unsigned char*)malloc(iv_size);
    if (!iv_work) {
        return result;
    }
    
    if (!RAND_bytes(iv_work, iv_size)) {
        free(iv_work);
        return result;
    }
    
    // Store IV for return
    result.iv = (unsigned char*)malloc(iv_size);
    if (!result.iv) {
        free(iv_work);
        return result;
    }
    memcpy(result.iv, iv_work, iv_size);
    
    // Store key for return
    result.key = (unsigned char*)malloc(key_size);
    if (!result.key) {
        free(iv_work);
        free(result.iv);
        return result;
    }
    memcpy(result.key, key, key_size);
    
    // Apply PKCS#7 padding
    int padding_len = block_size - (data_len % block_size);
    size_t padded_len = data_len + padding_len;
    
    unsigned char* padded_data = (unsigned char*)malloc(padded_len);
    if (!padded_data) {
        free(iv_work);
        free(result.iv);
        free(result.key);
        return result;
    }
    
    memcpy(padded_data, data, data_len);
    memset(padded_data + data_len, padding_len, padding_len);
    
    // Allocate encrypted data buffer
    result.encrypted_data = (unsigned char*)malloc(padded_len);
    if (!result.encrypted_data) {
        free(padded_data);
        free(iv_work);
        free(result.iv);
        free(result.key);
        return result;
    }
    result.encrypted_len = padded_len;
    
    // Setup AES encryption key and perform encryption
    AES_KEY aes_key;
    if (AES_set_encrypt_key(result.key, key_size * 8, &aes_key) != 0) {
        free(result.encrypted_data);
        free(padded_data);
        free(iv_work);
        free(result.iv);
        free(result.key);
        result.encrypted_data = NULL;
        result.encrypted_len = 0;
        result.iv = NULL;
        result.key = NULL;
        return result;
    }
    
    AES_cbc_encrypt(padded_data, result.encrypted_data, padded_len, &aes_key, iv_work, AES_ENCRYPT);
    
    free(padded_data);
    free(iv_work);
    
    return result;
}
```