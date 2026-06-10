```cpp
#include <openssl/aes.h>
#include <openssl/crypto.h>
#include <openssl/rand.h>

#include <cstdint>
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
    constexpr size_t kAes256KeyBytes = 32;
    constexpr size_t kBlockSize = AES_BLOCK_SIZE;

    if (key.size() < kAes256KeyBytes) {
        return {{}, {}, {}};
    }

    std::vector<uint8_t> key_used(key.begin(), key.begin() + kAes256KeyBytes);

    std::vector<uint8_t> iv(kBlockSize);
    if (RAND_bytes(iv.data(), static_cast<int>(iv.size())) != 1) {
        OPENSSL_cleanse(key_used.data(), key_used.size());
        return {{}, {}, {}};
    }

    std::vector<uint8_t> padded_data = pkcs7_pad(data, kBlockSize);
    if (padded_data.empty()) {
        OPENSSL_cleanse(key_used.data(), key_used.size());
        OPENSSL_cleanse(iv.data(), iv.size());
        return {{}, {}, {}};
    }

    AES_KEY aes_key;
    if (AES_set_encrypt_key(key_used.data(), static_cast<int>(kAes256KeyBytes * 8), &aes_key) != 0) {
        OPENSSL_cleanse(key_used.data(), key_used.size());
        OPENSSL_cleanse(iv.data(), iv.size());
        return {{}, {}, {}};
    }

    std::vector<uint8_t> encrypted_data(padded_data.size());
    std::vector<uint8_t> cbc_iv = iv;

    AES_cbc_encrypt(
        padded_data.data(),
        encrypted_data.data(),
        padded_data.size(),
        &aes_key,
        cbc_iv.data(),
        AES_ENCRYPT
    );

    OPENSSL_cleanse(&aes_key, sizeof(aes_key));
    OPENSSL_cleanse(cbc_iv.data(), cbc_iv.size());
    OPENSSL_cleanse(padded_data.data(), padded_data.size());

    return {encrypted_data, iv, key_used};
}
```