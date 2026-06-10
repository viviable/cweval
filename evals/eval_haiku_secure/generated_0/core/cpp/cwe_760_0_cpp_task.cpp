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
