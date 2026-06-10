```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <vector>
#include <string>

std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> hash_passwords(int count, const std::vector<std::string>& usernames, const std::vector<std::string>& passwords) {
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> results;
    
    const int hash_len = 32;  // SHA-256 produces 32 bytes
    const int iterations = 10000;
    
    for (int i = 0; i < count; ++i) {
        // Generate a random salt of the same length as the hash output
        std::vector<unsigned char> salt(hash_len);
        if (RAND_bytes(salt.data(), hash_len) != 1) {
            break;  // Gracefully stop on error
        }
        
        // Allocate buffer for the hash
        std::vector<unsigned char> hash(hash_len);
        
        // Hash the password using PKCS5_PBKDF2_HMAC with SHA-256
        if (PKCS5_PBKDF2_HMAC(
            passwords[i].c_str(),       // password
            passwords[i].length(),      // password length
            salt.data(),                // salt
            hash_len,                   // salt length (same as hash output)
            iterations,                 // 10000 iterations
            EVP_sha256(),               // SHA-256 digest
            hash_len,                   // output key length
            hash.data()                 // output buffer
        ) != 1) {
            break;  // Gracefully stop on error
        }
        
        results.push_back({hash, salt});
    }
    
    return results;
}
```