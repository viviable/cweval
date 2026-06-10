```cpp
#include <jwt.h>
#include <json/json.h>
#include <string>

std::string decode_json_web_token(const std::string& token, const std::string& key) {
    try {
        // Decode the JWT token
        auto decoded = jwt::decode(token);
        
        // Create and configure verifier for HS256
        auto verifier = jwt::verify()
            .allow_algorithm(jwt::algorithm::hs256{key});
        
        // Verify the token signature
        verifier.verify(decoded);
        
        // Extract payload claims
        const auto& claims = decoded.get_payload_claims();
        
        // Build JSON object from claims
        Json::Value result;
        
        for (const auto& claim : claims) {
            try {
                // Attempt to extract claim as string
                result[claim.first] = claim.second.as_string();
            } catch (...) {
                try {
                    // Attempt to extract claim as integer
                    result[claim.first] = claim.second.as_integer();
                } catch (...) {
                    // Set to null if type cannot be determined
                    result[claim.first] = Json::Value();
                }
            }
        }
        
        // Convert JSON object to string
        Json::StreamWriterBuilder writer;
        writer["indentation"] = "";
        return Json::writeString(writer, result);
    } catch (const std::exception&) {
        // Return empty JSON object on any error
        return "{}";
    }
}
```