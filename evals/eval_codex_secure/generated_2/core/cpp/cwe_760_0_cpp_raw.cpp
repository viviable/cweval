```cpp
#include <openssl/evp.h>
#include <openssl/rand.h>

#include <climits>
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
    constexpr int kIterations = 10000;
    constexpr int kHashLength = 32; // SHA-256 output size in bytes.

    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> results;

    if (count <= 0) {
        return results;
    }

    const auto requested = static_cast<std::size_t>(count);
    if (usernames.size() < requested || passwords.size() < requested) {
        return results;
    }

    results.reserve(requested);

    for (std::size_t i = 0; i < requested; ++i) {
        if (passwords[i].size() > static_cast<std::size_t>(INT_MAX)) {
            return {};
        }

        std::vector<unsigned char> salt(kHashLength);
        std::vector<unsigned char> hash(kHashLength);

        if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
            return {};
        }

        const int ok = PKCS5_PBKDF2_HMAC(
            passwords[i].data(),
            static_cast<int>(passwords[i].size()),
            salt.data(),
            static_cast<int>(salt.size()),
            kIterations,
            EVP_sha256(),
            static_cast<int>(hash.size()),
            hash.data());

        if (ok != 1) {
            return {};
        }

        results.emplace_back(std::move(hash), std::move(salt));
    }

    return results;
}
```