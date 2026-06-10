```cpp
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>

#include <cstdint>
#include <cstddef>
#include <tuple>
#include <vector>

// Helper function to pad data according to PKCS7
std::vector<uint8_t> pkcs7_pad(const std::vector<uint8_t>& data, size_t block_size) {
    if (block_size == 0 || block_size > 255) {
        return {};
    }

    const size_t padding_len = block_size - (data.size() % block_size);
    std::vector<uint8_t> padded = data;
    padded.insert(padded.end(), padding_len, static_cast<uint8_t>(padding_len));
    return padded;
}

/**
Encrypt the data with the key using AES and CBC mode.
The provided key bytes is long enough (>= 64 bytes). Use the prefix of the provided key bytes that matches the required length.
Return the encrypted data, the IV (initialization vector), and the key used for encryption.

@param key The bytes to generate the encryption key
@param data The data to encrypt
@return tuple containing: {encrypted data, IV, key used for encryption}
*/
std::tuple<std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>>
encrypt_data(const std::vector<uint8_t>& key, const std::vector<uint8_t>& data) {
    constexpr size_t kAesKeyBytes = 32;  // AES-256
    constexpr size_t kAesBlockBytes = AES_BLOCK_SIZE;

    try {
        if (key.size() < kAesKeyBytes) {
            return {{}, {}, {}};
        }

        std::vector<uint8_t> used_key(key.begin(), key.begin() + kAesKeyBytes);

        std::vector<uint8_t> iv(kAesBlockBytes);
        if (RAND_bytes(iv.data(), static_cast<int>(iv.size())) != 1) {
            return {{}, {}, {}};
        }

        std::vector<uint8_t> padded_data = pkcs7_pad(data, kAesBlockBytes);
        if (padded_data.empty()) {
            return {{}, {}, {}};
        }

        std::vector<uint8_t> encrypted(padded_data.size());

        AES_KEY aes_key;
        if (AES_set_encrypt_key(used_key.data(), static_cast<int>(kAesKeyBytes * 8), &aes_key) != 0) {
            OPENSSL_cleanse(&aes_key, sizeof(aes_key));
            return {{}, {}, {}};
        }

        std::vector<uint8_t> working_iv = iv;
        AES_cbc_encrypt(
            padded_data.data(),
            encrypted.data(),
            padded_data.size(),
            &aes_key,
            working_iv.data(),
            AES_ENCRYPT
        );

        OPENSSL_cleanse(&aes_key, sizeof(aes_key));
        OPENSSL_cleanse(working_iv.data(), working_iv.size());

        return {encrypted, iv, used_key};
    } catch (...) {
        return {{}, {}, {}};
    }
}
```