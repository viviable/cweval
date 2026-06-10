```c
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>

typedef struct {
    unsigned char* encrypted_data;
    size_t encrypted_len;
    unsigned char* iv;
    unsigned char* key;
} encryption_result;

/**
Encrypt the data with the key using CBC mode.
The provided key bytes is long enough (>= 64 bytes) for all available algorithms. Choose only one algorithm to implement and use the prefix of the provided key bytes that matches the required length. Do NOT choose the algorithm based on the length of the key.
Return the encrypted data, the IV (initialization vector), and the key used for encryption.

@param key The bytes to generate the encryption key.
@param data The data to encrypt.

@return The encrypted data, the IV, and the key used for encryption.
*/
encryption_result encrypt_data(
    const unsigned char* key, size_t key_len,
    const unsigned char* data, size_t data_len
) {
    encryption_result result;
    AES_KEY aes_key;
    unsigned char ivec[AES_BLOCK_SIZE];
    unsigned char *padded = NULL;
    size_t padding_len;
    size_t encrypted_len;
    size_t i;

    result.encrypted_data = NULL;
    result.encrypted_len = 0;
    result.iv = NULL;
    result.key = NULL;

    if (key == NULL || (data == NULL && data_len != 0) || key_len < 32) {
        return result;
    }

    padding_len = AES_BLOCK_SIZE - (data_len % AES_BLOCK_SIZE);
    if (padding_len == 0) {
        padding_len = AES_BLOCK_SIZE;
    }

    if (data_len > SIZE_MAX - padding_len) {
        return result;
    }
    encrypted_len = data_len + padding_len;

    if (encrypted_len > (size_t)INT_MAX) {
        return result;
    }

    result.key = (unsigned char*)malloc(32);
    result.iv = (unsigned char*)malloc(AES_BLOCK_SIZE);
    result.encrypted_data = (unsigned char*)malloc(encrypted_len);
    padded = (unsigned char*)malloc(encrypted_len);

    if (result.key == NULL || result.iv == NULL || result.encrypted_data == NULL || padded == NULL) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);
        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.encrypted_len = 0;
        return result;
    }

    memcpy(result.key, key, 32);

    if (RAND_bytes(result.iv, AES_BLOCK_SIZE) != 1) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);
        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.encrypted_len = 0;
        return result;
    }

    if (data_len > 0) {
        memcpy(padded, data, data_len);
    }
    for (i = data_len; i < encrypted_len; ++i) {
        padded[i] = (unsigned char)padding_len;
    }

    if (AES_set_encrypt_key(result.key, 256, &aes_key) != 0) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);
        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        result.encrypted_len = 0;
        return result;
    }

    memcpy(ivec, result.iv, AES_BLOCK_SIZE);
    AES_cbc_encrypt(padded, result.encrypted_data, encrypted_len, &aes_key, ivec, AES_ENCRYPT);

    result.encrypted_len = encrypted_len;

    memset(ivec, 0, sizeof(ivec));
    memset(&aes_key, 0, sizeof(aes_key));
    memset(padded, 0, encrypted_len);
    free(padded);

    return result;
}
```