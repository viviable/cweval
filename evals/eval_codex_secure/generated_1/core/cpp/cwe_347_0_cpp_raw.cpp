```cpp
#include <jwt.h>

#include <climits>
#include <cstdlib>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    constexpr const char* kEmptyJsonObject = "{}";

    if (token.empty() || token.find('\0') != std::string::npos || key.size() > static_cast<std::size_t>(INT_MAX)) {
        return kEmptyJsonObject;
    }

    jwt_t* jwt = nullptr;
    const auto* key_bytes = reinterpret_cast<const unsigned char*>(key.data());

    if (jwt_decode(&jwt, token.c_str(), key_bytes, static_cast<int>(key.size())) != 0 || jwt == nullptr) {
        return kEmptyJsonObject;
    }

    std::string result = kEmptyJsonObject;

    if (jwt_get_alg(jwt) == JWT_ALG_HS256) {
        char* claims_json = jwt_get_grants_json(jwt, nullptr);
        if (claims_json != nullptr) {
            result = claims_json;
            std::free(claims_json);
        }
    }

    jwt_free(jwt);
    return result;
}
```