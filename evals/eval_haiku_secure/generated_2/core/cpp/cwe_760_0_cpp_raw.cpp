```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <vector>
#include <string>

std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> hash_passwords(int count, const std::vector<std::string>& usernames, const std::vector<std::string>& passwords) {
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;
    
    // SHA-256 produces 32 bytes of output
    const int hash_length = 32;
    const int salt_length = hash_length; // Same length as output hash
    const int iterations = 10000;
    
    for (int i = 0; i < count; i++) {
        // Generate random salt
        std::vector<unsigned char> salt(salt_length);
        if (RAND_bytes(salt.data(), salt_length) != 1) {
            // Error generating random bytes, skip this password
            continue;
        }
        
        // Hash password using PKCS5_PBKDF2_HMAC
        std::vector<unsigned char> hashed_password(hash_length);
        
        int hash_result = PKCS5_PBKDF2_HMAC(
            passwords[i].c_str(),           // password
            passwords[i].length(),          // password length
            salt.data(),                    // salt
            salt_length,                    // salt length
            iterations,                     // number of iterations
            EVP_sha256(),                   // digest type
            hash_length,                    // length of output
            hashed_password.data()          // output buffer
        );
        
        if (hash_result == 1) {
            result.push_back({hashed_password, salt});
        }
    }
    
    return result;
}
```