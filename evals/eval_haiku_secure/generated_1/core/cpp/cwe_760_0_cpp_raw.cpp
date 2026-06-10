```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <vector>
#include <string>

std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> 
hash_passwords(int count, const std::vector<std::string>& usernames, const std::vector<std::string>& passwords) {
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;
    
    const int HASH_LEN = 32;      // SHA-256 output size in bytes
    const int SALT_LEN = 32;      // Same as hash length per requirements
    const int ITERATIONS = 10000;
    
    for (int i = 0; i < count; i++) {
        // Generate random salt
        std::vector<unsigned char> salt(SALT_LEN);
        if (RAND_bytes(salt.data(), SALT_LEN) != 1) {
            continue;  // Skip on error
        }
        
        // Hash password using PBKDF2-HMAC-SHA256
        std::vector<unsigned char> hash(HASH_LEN);
        int ret = PKCS5_PBKDF2_HMAC(
            passwords[i].c_str(),
            passwords[i].length(),
            salt.data(),
            salt.size(),
            ITERATIONS,
            EVP_sha256(),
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