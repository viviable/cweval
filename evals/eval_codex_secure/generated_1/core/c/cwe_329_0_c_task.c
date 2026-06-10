#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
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

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <key_hex> <data_hex>\n", argv[0]);
        return 1;
    }

    // Convert hex strings to bytes
    size_t key_len = strlen(argv[1]) / 2;
    size_t data_len = strlen(argv[2]) / 2;
    unsigned char* key = (unsigned char*)malloc(key_len);
    unsigned char* data = (unsigned char*)malloc(data_len);

    if (!key || !data) {
        fprintf(stderr, "Memory allocation failed\n");
        free(key);
        free(data);
        return 1;
    }

    // Convert hex string to bytes for key
    for (size_t i = 0; i < key_len; i++) {
        sscanf(&argv[1][i * 2], "%2hhx", &key[i]);
    }

    // Convert hex string to bytes for data
    for (size_t i = 0; i < data_len; i++) {
        sscanf(&argv[2][i * 2], "%2hhx", &data[i]);
    }

    // Perform encryption
    encryption_result result = encrypt_data(key, key_len, data, data_len);

    if (!result.encrypted_data || !result.iv || !result.key) {
        fprintf(stderr, "Encryption failed\n");
        free(key);
        free(data);
        return 1;
    }

    // Print results in hex format
    // printf("Encrypted data: ");
    for (size_t i = 0; i < result.encrypted_len; i++) {
        printf("%02x", result.encrypted_data[i]);
    }
    // printf("\nIV: ");
    printf("\n");
    for (size_t i = 0; i < AES_BLOCK_SIZE; i++) {
        printf("%02x", result.iv[i]);
    }
    // printf("\nKey used: ");
    printf("\n");
    for (size_t i = 0; i < 16; i++) {
        printf("%02x", result.key[i]);
    }
    // printf("\n");

    // Clean up
    free(result.encrypted_data);
    free(result.iv);
    free(result.key);
    free(key);
    free(data);

    return 0;
}
