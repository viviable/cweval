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
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> results;

    if (count <= 0 || passwords.empty()) {
        return results;
    }

    const EVP_MD* digest = EVP_sha256();
    if (digest == nullptr) {
        return results;
    }

    const int hash_len = EVP_MD_size(digest);
    if (hash_len <= 0) {
        return results;
    }

    const std::size_t n = std::min<std::size_t>(
        static_cast<std::size_t>(count),
        std::min(usernames.size(), passwords.size()));

    results.reserve(n);

    constexpr int iterations = 10000;

    for (std::size_t i = 0; i < n; ++i) {
        const std::string& password = passwords[i];

        if (password.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            continue;
        }

        std::vector<unsigned char> salt(static_cast<std::size_t>(hash_len));
        std::vector<unsigned char> hash(static_cast<std::size_t>(hash_len));

        if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
            continue;
        }

        const int ok = PKCS5_PBKDF2_HMAC(
            password.data(),
            static_cast<int>(password.size()),
            salt.data(),
            static_cast<int>(salt.size()),
            iterations,
            digest,
            static_cast<int>(hash.size()),
            hash.data());

        if (ok != 1) {
            continue;
        }

        results.emplace_back(std::move(hash), std::move(salt));
    }

    return results;
}
```