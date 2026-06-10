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
