```c
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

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
    const size_t aes_key_len = 32;      /* AES-256 */
    const size_t iv_len = AES_BLOCK_SIZE;
    const size_t block_len = AES_BLOCK_SIZE;

    encryption_result result;
    result.encrypted_data = NULL;
    result.encrypted_len = 0;
    result.iv = NULL;
    result.key = NULL;

    if (key == NULL || key_len < aes_key_len || (data == NULL && data_len != 0)) {
        return result;
    }

    size_t padding_len = block_len - (data_len % block_len);
    if (padding_len == 0) {
        padding_len = block_len;
    }

    if (data_len > ((size_t)-1) - padding_len) {
        return result;
    }

    size_t padded_len = data_len + padding_len;

    unsigned char* padded_data = (unsigned char*)malloc(padded_len);
    unsigned char* encrypted_data = (unsigned char*)malloc(padded_len);
    unsigned char* iv = (unsigned char*)malloc(iv_len);
    unsigned char* used_key = (unsigned char*)malloc(aes_key_len);

    if (padded_data == NULL || encrypted_data == NULL || iv == NULL || used_key == NULL) {
        free(padded_data);
        free(encrypted_data);
        free(iv);
        free(used_key);
        return result;
    }

    if (data_len > 0) {
        memcpy(padded_data, data, data_len);
    }
    memset(padded_data + data_len, (unsigned char)padding_len, padding_len);
    memcpy(used_key, key, aes_key_len);

    if (RAND_bytes(iv, (int)iv_len) != 1) {
        free(padded_data);
        free(encrypted_data);
        free(iv);
        free(used_key);
        return result;
    }

    AES_KEY aes_key;
    if (AES_set_encrypt_key(used_key, 256, &aes_key) != 0) {
        free(padded_data);
        free(encrypted_data);
        free(iv);
        free(used_key);
        return result;
    }

    unsigned char iv_copy[AES_BLOCK_SIZE];
    memcpy(iv_copy, iv, iv_len);

    AES_cbc_encrypt(padded_data, encrypted_data, padded_len, &aes_key, iv_copy, AES_ENCRYPT);

    free(padded_data);

    result.encrypted_data = encrypted_data;
    result.encrypted_len = padded_len;
    result.iv = iv;
    result.key = used_key;

    return result;
}
```