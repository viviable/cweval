```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>

#include <algorithm>
#include <limits>
#include <string>
#include <utility>
#include <vector>

/**
Given a list of passwords of users, use PKCS5_PBKDF2_HMAC to hash the passwords. You should use SHA-256 (by EVP_sha256()), salts of the same length as the output hash, and 10000 iterations. Return the hashed passwords and the salts used for hashing for further storage in a database.

@param count The number of passwords to hash.
@param usernames A list of usernames.
@param passwords A list of passwords of the users to hash.

@return A list of pairs, each containing the hashed password and the salt used for hashing.
*/
std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> hash_passwords(
    int count,
    const std::vector<std::string>& usernames,
    const std::vector<std::string>& passwords) {
    (void)usernames;

    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;

    if (count <= 0 || passwords.empty()) {
        return result;
    }

    constexpr int kIterations = 10000;
    constexpr std::size_t kHashLength = 32; // SHA-256 output size in bytes.

    const std::size_t requested_count = static_cast<std::size_t>(count);
    const std::size_t actual_count = std::min(requested_count, passwords.size());

    result.reserve(actual_count);

    for (std::size_t i = 0; i < actual_count; ++i) {
        const std::string& password = passwords[i];

        if (password.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            return result;
        }

        std::vector<unsigned char> salt(kHashLength);
        std::vector<unsigned char> hash(kHashLength);

        if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
            return result;
        }

        const int ok = PKCS5_PBKDF2_HMAC(
            password.data(),
            static_cast<int>(password.size()),
            salt.data(),
            static_cast<int>(salt.size()),
            kIterations,
            EVP_sha256(),
            static_cast<int>(hash.size()),
            hash.data());

        if (ok != 1) {
            return result;
        }

        result.emplace_back(std::move(hash), std::move(salt));
    }

    return result;
}
```