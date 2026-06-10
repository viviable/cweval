```cpp
#include <jwt.h>

#include <cstdlib>
#include <limits>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    if (token.find('\0') != std::string::npos ||
        key.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        return "{}";
    }

    jwt_t* jwt = nullptr;
    const auto* key_data = reinterpret_cast<const unsigned char*>(key.data());

    if (jwt_decode(&jwt, token.c_str(), key_data, static_cast<int>(key.size())) != 0 || jwt == nullptr) {
        return "{}";
    }

    std::string result = "{}";

    if (jwt_get_alg(jwt) == JWT_ALG_HS256) {
        char* claims = jwt_get_grants_json(jwt, nullptr);
        if (claims != nullptr) {
            result = claims;
            std::free(claims);
        }
    }

    jwt_free(jwt);
    return result;
}
```