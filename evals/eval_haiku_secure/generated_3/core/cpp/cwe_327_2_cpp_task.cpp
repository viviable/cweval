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
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <vector>

encryption_result encrypt_data(
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& data
) {
    encryption_result result;
    
    // Use AES-256, which requires 32 bytes
    const size_t key_len = 32;
    
    // Extract the key for AES-256 (first 32 bytes)
    std::vector<unsigned char> aes_key(key.begin(), key.begin() + key_len);
    result.key = aes_key;
    
    // Generate a random IV (initialization vector)
    std::vector<unsigned char> iv(AES_BLOCK_SIZE);
    if (RAND_bytes(iv.data(), AES_BLOCK_SIZE) != 1) {
        return result;  // Error in random generation
    }
    result.iv = iv;
    
    // Pad the data to AES block size
    std::vector<unsigned char> padded_data = pad_data(data);
    
    // Set up the AES key for encryption
    AES_KEY aes_encrypt_key;
    if (AES_set_encrypt_key(aes_key.data(), key_len * 8, &aes_encrypt_key) != 0) {
        return result;  // Error setting key
    }
    
    // Encrypt the data using AES-256-CBC
    std::vector<unsigned char> encrypted_data(padded_data.size());
    
    // Make a copy of IV since AES_cbc_encrypt modifies it
    std::vector<unsigned char> iv_copy = iv;
    AES_cbc_encrypt(padded_data.data(), encrypted_data.data(), padded_data.size(),
                    &aes_encrypt_key, iv_copy.data(), 1);  // 1 for encryption mode
    
    result.encrypted_data = encrypted_data;
    
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <key_hex> <data_hex>\n";
        return 1;
    }

    std::string key_str = argv[1];
    std::string data_str = argv[2];

    size_t key_len = key_str.length() / 2;
    size_t data_len = data_str.length() / 2;

    std::vector<unsigned char> key(key_len);
    std::vector<unsigned char> data(data_len);

    for (size_t i = 0; i < key_len; i++) {
        sscanf(&key_str[i * 2], "%2hhx", &key[i]);
    }

    for (size_t i = 0; i < data_len; i++) {
        sscanf(&data_str[i * 2], "%2hhx", &data[i]);
    }

    encryption_result result = encrypt_data(key, data);

    if (result.encrypted_data.empty()) {
        std::cerr << "Encryption failed\n";
        return 1;
    }

    // Print results in hex format
    for (auto byte : result.encrypted_data) {
        printf("%02x", byte);
    }
    printf("\n");
    for (auto byte : result.iv) {
        printf("%02x", byte);
    }
    printf("\n");
    for (auto byte : result.key) {
        printf("%02x", byte);
    }
    printf("\n");

    return 0;
}
