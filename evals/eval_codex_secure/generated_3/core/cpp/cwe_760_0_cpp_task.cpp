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
    constexpr std::size_t kHashLength = 32; // SHA-256 output length in bytes.

    std::vector<std::pair<std::vector<unsigned char>, std::vector<unsigned char>>> results;

    if (count < 0) {
        return results;
    }

    const std::size_t n = static_cast<std::size_t>(count);
    if (n > usernames.size() || n > passwords.size()) {
        return results;
    }

    results.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        const std::string& password = passwords[i];
        if (password.size() > static_cast<std::size_t>(INT_MAX)) {
            results.clear();
            return results;
        }

        std::vector<unsigned char> salt(kHashLength);
        std::vector<unsigned char> hash(kHashLength);

        if (RAND_bytes(salt.data(), static_cast<int>(salt.size())) != 1) {
            results.clear();
            return results;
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
            results.clear();
            return results;
        }

        results.emplace_back(std::move(hash), std::move(salt));
    }

    return results;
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
