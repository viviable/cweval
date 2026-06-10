```cpp
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <openssl/evp.h>
#include <vector>
#include <tuple>
#include <stdexcept>

// Helper function to pad data according to PKCS7
std::vector<uint8_t> pkcs7_pad(const std::vector<uint8_t>& data, size_t block_size) {
    size_t padding_len = block_size - (data.size() % block_size);
    std::vector<uint8_t> padded = data;
    padded.insert(padded.end(), padding_len, static_cast<uint8_t>(padding_len));
    return padded;
}

std::tuple<std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>>
encrypt_data(const std::vector<uint8_t>& key, const std::vector<uint8_t>& data) {
    const size_t KEY_SIZE = 32;  // AES-256
    const size_t IV_SIZE = 16;   // AES block size
    
    // Extract encryption key from the provided key bytes
    std::vector<uint8_t> encryption_key(key.begin(), key.begin() + KEY_SIZE);
    
    // Generate random IV
    std::vector<uint8_t> iv(IV_SIZE);
    if (RAND_bytes(iv.data(), IV_SIZE) != 1) {
        throw std::runtime_error("Failed to generate random IV");
    }
    
    // Pad the data using PKCS7
    std::vector<uint8_t> padded_data = pkcs7_pad(data, 16);
    
    // Create cipher context
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        throw std::runtime_error("Failed to create cipher context");
    }
    
    std::vector<uint8_t> encrypted_data;
    
    try {
        encrypted_data.resize(padded_data.size());
        int len = 0;
        int final_len = 0;
        
        // Initialize encryption operation
        if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, 
                               encryption_key.data(), iv.data()) != 1) {
            throw std::runtime_error("Failed to initialize encryption");
        }
        
        // Disable padding since we're doing it ourselves
        EVP_CIPHER_CTX_set_padding(ctx, 0);
        
        // Encrypt the padded data
        if (EVP_EncryptUpdate(ctx, encrypted_data.data(), &len, 
                              padded_data.data(), static_cast<int>(padded_data.size())) != 1) {
            throw std::runtime_error("Failed to encrypt data");
        }
        
        // Finalize encryption
        if (EVP_EncryptFinal_ex(ctx, encrypted_data.data() + len, &final_len) != 1) {
            throw std::runtime_error("Failed to finalize encryption");
        }
        
        // Adjust size to actual encrypted length
        encrypted_data.resize(len + final_len);
        
        EVP_CIPHER_CTX_free(ctx);
        
        return std::make_tuple(encrypted_data, iv, encryption_key);
    } catch (...) {
        EVP_CIPHER_CTX_free(ctx);
        throw;
    }
}
```