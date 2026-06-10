```c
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
```