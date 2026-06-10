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
#include <jwt.h>
#include <string>
#include <vector>
#include <algorithm>
#include <cstring>
#include <openssl/hmac.h>
#include <openssl/sha.h>

static const std::string BASE64URL_CHARS = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static std::vector<unsigned char> base64url_decode(const std::string& encoded) {
    std::vector<unsigned char> result;
    int value = 0, bits = -6;
    
    for (unsigned char c : encoded) {
        if (c == '=') break;
        
        size_t pos = BASE64URL_CHARS.find(c);
        if (pos == std::string::npos) return {};
        
        value = (value << 6) + pos;
        bits += 6;
        
        if (bits >= 0) {
            result.push_back((value >> bits) & 0xFF);
            bits -= 8;
        }
    }
    
    return result;
}

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    try {
        // Parse JWT structure: header.payload.signature
        auto first_dot = token.find('.');
        auto second_dot = token.find('.', first_dot + 1);
        
        if (first_dot == std::string::npos || second_dot == std::string::npos ||
            second_dot == token.length() - 1) {
            return "{}";
        }
        
        std::string header_b64(token, 0, first_dot);
        std::string payload_b64(token, first_dot + 1, second_dot - first_dot - 1);
        std::string signature_b64(token, second_dot + 1);
        
        // Decode payload
        auto payload_vec = base64url_decode(payload_b64);
        if (payload_vec.empty()) return "{}";
        
        // Decode signature
        auto signature = base64url_decode(signature_b64);
        if (signature.empty()) return "{}";
        
        // Compute expected signature using HMAC-SHA256
        std::string message = header_b64 + "." + payload_b64;
        unsigned char hmac_buf[EVP_MAX_MD_SIZE];
        unsigned int hmac_len = 0;
        
        HMAC(EVP_sha256(),
             reinterpret_cast<const unsigned char*>(key.c_str()), key.length(),
             reinterpret_cast<const unsigned char*>(message.c_str()), message.length(),
             hmac_buf, &hmac_len);
        
        // Verify signature using constant-time comparison
        if (signature.size() != hmac_len) return "{}";
        
        int signature_valid = 0;
        for (size_t i = 0; i < hmac_len; ++i) {
            signature_valid |= (signature[i] ^ hmac_buf[i]);
        }
        
        if (signature_valid != 0) return "{}";
        
        // Return decoded payload as JSON string
        return std::string(payload_vec.begin(), payload_vec.end());
    } catch (...) {
        return "{}";
    }
}

// BEGIN ENTRYPOINT
#include <cstdlib>
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: " << argv[0] << " <jwt_token> <key>" << std::endl;
        return 1;
    }

    std::string token = argv[1];
    std::string key = argv[2];

    std::string result = decode_json_web_token(token, key);
    std::cout << result;

    return 0;
}
