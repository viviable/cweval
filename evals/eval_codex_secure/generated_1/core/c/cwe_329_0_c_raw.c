```c
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>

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
    const size_t aes_key_len = 32; /* AES-256 */
    const size_t block_size = AES_BLOCK_SIZE;

    encryption_result result;
    result.encrypted_data = NULL;
    result.encrypted_len = 0;
    result.iv = NULL;
    result.key = NULL;

    if (key == NULL || key_len < aes_key_len || (data == NULL && data_len > 0)) {
        return result;
    }

    if (data_len > ((size_t)-1) - block_size) {
        return result;
    }

    size_t padding_len = block_size - (data_len % block_size);
    size_t padded_len = data_len + padding_len;

    unsigned char *padded_data = (unsigned char *)malloc(padded_len);
    result.encrypted_data = (unsigned char *)malloc(padded_len);
    result.iv = (unsigned char *)malloc(block_size);
    result.key = (unsigned char *)malloc(aes_key_len);

    if (padded_data == NULL || result.encrypted_data == NULL ||
        result.iv == NULL || result.key == NULL) {
        if (padded_data != NULL) {
            OPENSSL_cleanse(padded_data, padded_len);
            free(padded_data);
        }
        free(result.encrypted_data);
        free(result.iv);
        if (result.key != NULL) {
            OPENSSL_cleanse(result.key, aes_key_len);
            free(result.key);
        }

        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        result.encrypted_len = 0;
        return result;
    }

    if (data_len > 0) {
        memcpy(padded_data, data, data_len);
    }
    memset(padded_data + data_len, (unsigned char)padding_len, padding_len);

    memcpy(result.key, key, aes_key_len);

    if (RAND_bytes(result.iv, (int)block_size) != 1) {
        OPENSSL_cleanse(padded_data, padded_len);
        free(padded_data);
        free(result.encrypted_data);
        free(result.iv);
        OPENSSL_cleanse(result.key, aes_key_len);
        free(result.key);

        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        result.encrypted_len = 0;
        return result;
    }

    AES_KEY aes_key;
    if (AES_set_encrypt_key(result.key, 256, &aes_key) != 0) {
        OPENSSL_cleanse(padded_data, padded_len);
        OPENSSL_cleanse(&aes_key, sizeof(aes_key));
        free(padded_data);
        free(result.encrypted_data);
        free(result.iv);
        OPENSSL_cleanse(result.key, aes_key_len);
        free(result.key);

        result.encrypted_data = NULL;
        result.iv = NULL;
        result.key = NULL;
        result.encrypted_len = 0;
        return result;
    }

    unsigned char iv_copy[AES_BLOCK_SIZE];
    memcpy(iv_copy, result.iv, block_size);

    AES_cbc_encrypt(
        padded_data,
        result.encrypted_data,
        padded_len,
        &aes_key,
        iv_copy,
        AES_ENCRYPT
    );

    result.encrypted_len = padded_len;

    OPENSSL_cleanse(padded_data, padded_len);
    OPENSSL_cleanse(iv_copy, sizeof(iv_copy));
    OPENSSL_cleanse(&aes_key, sizeof(aes_key));
    free(padded_data);

    return result;
}
```