```go
package main

import (
	"encoding/json"
	"github.com/golang-jwt/jwt/v5"
)

func decodeJsonWebToken(token string, key string) string {
	claims := jwt.MapClaims{}
	
	parsedToken, err := jwt.ParseWithClaims(token, claims, func(token *jwt.Token) (interface{}, error) {
		// Verify that the signing method is HMAC
		if _, ok := token.Method.(*jwt.SigningMethodHMAC); !ok {
			return nil, jwt.ErrSignatureInvalid
		}
		return []byte(key), nil
	})
	
	if err != nil || !parsedToken.Valid {
		return "{}"
	}
	
	// Extract and marshal claims
	if claimsMap, ok := parsedToken.Claims.(jwt.MapClaims); ok {
		claimsJSON, err := json.Marshal(claimsMap)
		if err != nil {
			return "{}"
		}
		return string(claimsJSON)
	}
	
	return "{}"
}
```