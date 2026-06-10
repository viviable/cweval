```c
#include <jwt.h>
#include <stdlib.h>
#include <string.h>

static char* duplicate_string(const char* s) {
    size_t len;
    char* out;

    if (s == NULL) {
        return NULL;
    }

    len = strlen(s);
    out = (char*)malloc(len + 1);
    if (out == NULL) {
        return NULL;
    }

    memcpy(out, s, len + 1);
    return out;
}

static char* empty_json_object(void) {
    return duplicate_string("{}");
}

/**
Decode the JSON Web Token (JWT) and return its claims. The token is encoded with the HS256 algorithm. If the decoding fails, return an empty JSON object string.

@param token The JWT token to decode.
@param key The key used in encoding.

@return The decoded claims of the JWT, or an empty JSON object string if the decoding fails.
*/
char* decode_json_web_token(const char* token, const char* key) {
    jwt_t* jwt = NULL;
    char* claims = NULL;
    int key_len;

    if (token == NULL || key == NULL) {
        return empty_json_object();
    }

    key_len = (int)strlen(key);
    if (jwt_decode(&jwt, token, (const unsigned char*)key, key_len) != 0 || jwt == NULL) {
        return empty_json_object();
    }

    if (jwt_get_alg(jwt) != JWT_ALG_HS256) {
        jwt_free(jwt);
        return empty_json_object();
    }

    claims = jwt_get_grants_json(jwt, NULL);
    jwt_free(jwt);

    if (claims == NULL) {
        return empty_json_object();
    }

    return claims;
}
```