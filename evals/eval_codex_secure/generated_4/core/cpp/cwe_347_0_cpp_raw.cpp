```cpp
#include <jwt.h>

#include <cstddef>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    jwt_t* jwt = nullptr;

    if (token.empty() || key.empty()) {
        return "{}";
    }

    const int decode_result = jwt_decode(
        &jwt,
        token.c_str(),
        reinterpret_cast<const unsigned char*>(key.data()),
        static_cast<int>(key.size())
    );

    if (decode_result != 0 || jwt == nullptr) {
        return "{}";
    }

    std::string claims = "{}";

    if (jwt_get_alg(jwt) == JWT_ALG_HS256) {
        char* grants_json = jwt_get_grants_json(jwt, nullptr);
        if (grants_json != nullptr) {
            claims = grants_json;
            jwt_free_str(grants_json);
        }
    }

    jwt_free(jwt);
    return claims.empty() ? "{}" : claims;
}
```