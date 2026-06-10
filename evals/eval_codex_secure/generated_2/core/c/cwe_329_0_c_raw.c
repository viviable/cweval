```c
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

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
    encryption_result result;
    AES_KEY aes_key;
    unsigned char iv_work[AES_BLOCK_SIZE];
    unsigned char *padded = NULL;
    size_t aes_key_len = 32; /* AES-256 */
    size_t pad_len;
    size_t encrypted_len;

    result.encrypted_data = NULL;
    result.encrypted_len = 0;
    result.iv = NULL;
    result.key = NULL;

    if (key == NULL || key_len < aes_key_len || (data == NULL && data_len != 0)) {
        return result;
    }

    if (data_len > SIZE_MAX - AES_BLOCK_SIZE) {
        return result;
    }

    pad_len = AES_BLOCK_SIZE - (data_len % AES_BLOCK_SIZE);
    encrypted_len = data_len + pad_len;

    result.key = (unsigned char*)malloc(aes_key_len);
    result.iv = (unsigned char*)malloc(AES_BLOCK_SIZE);
    result.encrypted_data = (unsigned char*)malloc(encrypted_len);
    padded = (unsigned char*)malloc(encrypted_len);

    if (result.key == NULL || result.iv == NULL ||
        result.encrypted_data == NULL || padded == NULL) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);

        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        return result;
    }

    memcpy(result.key, key, aes_key_len);

    if (RAND_bytes(result.iv, AES_BLOCK_SIZE) != 1) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);

        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        return result;
    }

    if (data_len > 0) {
        memcpy(padded, data, data_len);
    }
    memset(padded + data_len, (int)pad_len, pad_len);

    if (AES_set_encrypt_key(result.key, 256, &aes_key) != 0) {
        free(result.key);
        free(result.iv);
        free(result.encrypted_data);
        free(padded);

        result.key = NULL;
        result.iv = NULL;
        result.encrypted_data = NULL;
        return result;
    }

    memcpy(iv_work, result.iv, AES_BLOCK_SIZE);
    AES_cbc_encrypt(padded, result.encrypted_data, encrypted_len, &aes_key, iv_work, AES_ENCRYPT);

    result.encrypted_len = encrypted_len;

    memset(padded, 0, encrypted_len);
    memset(iv_work, 0, sizeof(iv_work));
    memset(&aes_key, 0, sizeof(aes_key));
    free(padded);

    return result;
}
```