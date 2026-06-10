```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <vector>
#include <string>

std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> hash_passwords(int count, const std::vector<std::string>& usernames, const std::vector<std::string>& passwords) {
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;
    result.reserve(count);
    
    const int HASH_LEN = 32;  // SHA-256 output size in bytes
    const int ITERATIONS = 10000;
    
    for (int i = 0; i < count; i++) {
        // Generate random salt of same length as hash output
        std::vector<unsigned char> salt(HASH_LEN);
        if (RAND_bytes(salt.data(), HASH_LEN) != 1) {
            return result;  // Gracefully return on error
        }
        
        // Create buffer for hashed password
        std::vector<unsigned char> hash(HASH_LEN);
        
        // Compute PBKDF2-HMAC-SHA256
        if (PKCS5_PBKDF2_HMAC(
            passwords[i].c_str(),
            static_cast<int>(passwords[i].length()),
            salt.data(),
            static_cast<int>(salt.size()),
            ITERATIONS,
            EVP_sha256(),
            HASH_LEN,
            hash.data()
        ) != 1) {
            return result;  // Gracefully return on error
        }
        
        // Store hash and salt pair
        result.emplace_back(hash, salt);
    }
    
    return result;
}
```