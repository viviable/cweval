```c
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

/* Structure to hold the return values */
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

    if (key == NULL || data == NULL || key_len < aes_key_len) {
        return result;
    }

    if (data_len > SIZE_MAX - block_size) {
        return result;
    }

    size_t padding_len = block_size - (data_len % block_size);
    if (padding_len == 0) {
        padding_len = block_size;
    }

    size_t padded_len = data_len + padding_len;
    if (padded_len > UINT_MAX) {
        return result;
    }

    unsigned char *used_key = (unsigned char *)malloc(aes_key_len);
    unsigned char *iv = (unsigned char *)malloc(block_size);
    unsigned char *input = (unsigned char *)malloc(padded_len);
    unsigned char *encrypted = (unsigned char *)malloc(padded_len);

    if (used_key == NULL || iv == NULL || input == NULL || encrypted == NULL) {
        free(used_key);
        free(iv);
        free(input);
        free(encrypted);
        return result;
    }

    memcpy(used_key, key, aes_key_len);

    if (RAND_bytes(iv, (int)block_size) != 1) {
        free(used_key);
        free(iv);
        free(input);
        free(encrypted);
        return result;
    }

    if (data_len > 0) {
        memcpy(input, data, data_len);
    }
    memset(input + data_len, (unsigned char)padding_len, padding_len);

    AES_KEY aes_key;
    if (AES_set_encrypt_key(used_key, (int)(aes_key_len * 8), &aes_key) != 0) {
        free(used_key);
        free(iv);
        free(input);
        free(encrypted);
        return result;
    }

    unsigned char iv_copy[AES_BLOCK_SIZE];
    memcpy(iv_copy, iv, block_size);

    AES_cbc_encrypt(input, encrypted, padded_len, &aes_key, iv_copy, AES_ENCRYPT);

    free(input);

    result.encrypted_data = encrypted;
    result.encrypted_len = padded_len;
    result.iv = iv;
    result.key = used_key;

    return result;
}
```