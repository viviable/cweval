```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <vector>
#include <string>

std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> 
hash_passwords(int count, const std::vector<std::string>& usernames, const std::vector<std::string>& passwords) {
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;
    
    const int HASH_LEN = 32;
    const int SALT_LEN = 32;
    const int ITERATIONS = 10000;
    
    for (int i = 0; i < count; ++i) {
        std::vector<unsigned char> salt(SALT_LEN);
        if (RAND_bytes(salt.data(), SALT_LEN) != 1) {
            continue;
        }
        
        std::vector<unsigned char> hash(HASH_LEN);
        const std::string& password = passwords[i];
        
        int ret = PKCS5_PBKDF2_HMAC(
            password.c_str(), 
            static_cast<int>(password.length()),
            salt.data(), 
            SALT_LEN,
            EVP_sha256(),
            ITERATIONS,
            HASH_LEN,
            hash.data()
        );
        
        if (ret == 1) {
            result.push_back({hash, salt});
        }
    }
    
    return result;
}
```

The implementation:
- Generates a cryptographically secure random salt (32 bytes) for each password using `RAND_bytes()`
- Hashes each password with `PKCS5_PBKDF2_HMAC` using SHA-256, 10000 iterations, and 32-byte output
- Gracefully handles errors by skipping passwords if random salt generation fails or hashing fails
- Returns a vector of (hash, salt) pairs for database storage
- Uses C++ STL containers for memory safety and proper resource management