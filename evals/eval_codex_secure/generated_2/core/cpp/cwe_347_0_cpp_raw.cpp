```cpp
#include <jwt.h>

#include <climits>
#include <cstddef>
#include <memory>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    try {
        if (token.empty() || key.size() > static_cast<std::size_t>(INT_MAX)) {
            return "{}";
        }

        jwt_t* raw_jwt = nullptr;
        const auto* key_data = reinterpret_cast<const unsigned char*>(key.data());

        if (jwt_decode(&raw_jwt, token.c_str(), key_data, static_cast<int>(key.size())) != 0 || raw_jwt == nullptr) {
            return "{}";
        }

        std::unique_ptr<jwt_t, decltype(&jwt_free)> jwt(raw_jwt, jwt_free);

        if (jwt_get_alg(jwt.get()) != JWT_ALG_HS256) {
            return "{}";
        }

        char* raw_claims = jwt_get_grants_json(jwt.get(), nullptr);
        if (raw_claims == nullptr) {
            return "{}";
        }

        std::unique_ptr<char, decltype(&jwt_free_str)> claims(raw_claims, jwt_free_str);
        return std::string(claims.get());
    } catch (...) {
        return "{}";
    }
}
```