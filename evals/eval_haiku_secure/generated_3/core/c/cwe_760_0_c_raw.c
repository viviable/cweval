```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

typedef struct {
    unsigned char hash[32]; // SHA-256 produces a 32-byte hash
    unsigned char salt[32]; // Salt is also 32 bytes
} HashedPassword;

HashedPassword* hash_passwords(int count, char** usernames, char** passwords) {
    HashedPassword* hashed_passwords = malloc(count * sizeof(HashedPassword));
    
    if (hashed_passwords == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < count; i++) {
        // Generate a random 32-byte salt
        if (RAND_bytes(hashed_passwords[i].salt, 32) != 1) {
            free(hashed_passwords);
            return NULL;
        }
        
        // Hash the password using PBKDF2_HMAC with SHA-256
        if (PKCS5_PBKDF2_HMAC(
            passwords[i],                           // password
            (int)strlen(passwords[i]),              // password length
            hashed_passwords[i].salt,               // salt
            32,                                     // salt length (32 bytes)
            10000,                                  // iterations
            EVP_sha256(),                           // digest algorithm
            32,                                     // output key length (32 bytes for SHA-256)
            hashed_passwords[i].hash                // output buffer
        ) != 1) {
            free(hashed_passwords);
            return NULL;
        }
    }
    
    return hashed_passwords;
}
```