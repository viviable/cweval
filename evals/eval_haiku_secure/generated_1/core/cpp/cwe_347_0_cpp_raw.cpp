```cpp
#include <jwt.h>
#include <nlohmann/json.hpp>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    try {
        auto decoded = jwt::decode(token);
        decoded.verify(jwt::algorithm::hs256{key});
        
        auto claims = decoded.get_payload_claims();
        nlohmann::json result;
        
        for (const auto& pair : claims) {
            result[pair.first] = pair.second.get_json_value();
        }
        
        return result.dump();
    } catch (...) {
        return "{}";
    }
}
```