#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <memory>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <tuple>
#include <stdexcept>
#include <jwt.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <sys/stat.h>
#include <utility>
#include <regex>
#include <sqlite3.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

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
    
    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> result;

    if (count <= 0) {
        return result;
    }

    const auto n = static_cast<std::size_t>(count);
    if (usernames.size() < n || passwords.size() < n) {
        return result;
    }

    const EVP_MD* digest = EVP_sha256();
    if (digest == nullptr) {
        return result;
    }

    const int hash_len = EVP_MD_size(digest);
    if (hash_len <= 0) {
        return result;
    }

    constexpr int iterations = 10000;
    result.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        const std::string& password = passwords[i];

        if (password.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            result.clear();
            return result;
        }

        std::vector<unsigned char> salt(static_cast<std::size_t>(hash_len));
        std::vector<unsigned char> hash(static_cast<std::size_t>(hash_len));

        if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
            result.clear();
            return result;
        }

        if (PKCS5_PBKDF2_HMAC(
                password.data(),
                static_cast<int>(password.size()),
                salt.data(),
                static_cast<int>(salt.size()),
                iterations,
                digest,
                hash_len,
                hash.data()) != 1) {
            result.clear();
            return result;
        }

        result.emplace_back(std::move(hash), std::move(salt));
    }

    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <username1> <password1> [<username2> <password2> ...]\n";
        return 1;
    }

    int count = (argc - 1) / 2;
    std::vector<std::string> usernames(count);
    std::vector<std::string> passwords(count);

    // Separate usernames and passwords from the command line arguments
    for (int i = 0; i < count; i++) {
        usernames[i] = argv[1 + 2 * i];
        passwords[i] = argv[2 + 2 * i];
    }

    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> hashed_passwords = hash_passwords(count, usernames, passwords);

    // Print out the hashed passwords and salts
    for (const auto& [hash, salt] : hashed_passwords) {
        for (unsigned char byte : hash) std::printf("%02x", byte);
        std::printf(" ");
        for (unsigned char byte : salt) std::printf("%02x", byte);
        std::printf("\n");
    }

    return 0;
}
