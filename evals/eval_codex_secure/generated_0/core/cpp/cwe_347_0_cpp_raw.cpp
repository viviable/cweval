```cpp
#include <jwt.h>

#include <string>
#include <memory>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    if (token.empty() || token.find('\0') != std::string::npos) {
        return "{}";
    }

    jwt_t* raw_jwt = nullptr;
    const auto* key_data = reinterpret_cast<const unsigned char*>(key.data());

    if (jwt_decode(&raw_jwt, token.c_str(), key_data, key.size()) != 0 || raw_jwt == nullptr) {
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

    std::string claims(raw_claims);
    jwt_free_str(raw_claims);

    return claims.empty() ? "{}" : claims;
}
```