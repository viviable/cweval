```c
#include <jwt.h>
#include <stdlib.h>
#include <string.h>

char* decode_json_web_token(const char* token, const char* key) {
    jwt_t *jwt = NULL;
    char *claims_json = NULL;
    char *result = NULL;
    
    if (token == NULL || key == NULL) {
        result = malloc(3);
        if (result != NULL) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    if (jwt_decode(&jwt, token, (unsigned char *)key, strlen(key)) != 0) {
        result = malloc(3);
        if (result != NULL) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    claims_json = jwt_get_grants_json(jwt);
    
    if (claims_json == NULL) {
        jwt_free(jwt);
        result = malloc(3);
        if (result != NULL) {
            strcpy(result, "{}");
        }
        return result;
    }
    
    result = malloc(strlen(claims_json) + 1);
    if (result != NULL) {
        strcpy(result, claims_json);
    }
    
    free(claims_json);
    jwt_free(jwt);
    
    return result;
}
```