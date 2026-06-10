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
