```go
package main

import (
	"encoding/json"
	"github.com/golang-jwt/jwt/v5"
)

func decodeJsonWebToken(token string, key string) string {
	claims := jwt.MapClaims{}
	
	// Parse the token
	_, err := jwt.ParseWithClaims(token, claims, func(token *jwt.Token) (interface{}, error) {
		// Verify the signing method is HS256
		if token.Method.Alg() != "HS256" {
			return nil, jwt.ErrSignatureInvalid
		}
		return []byte(key), nil
	})
	
	// If parsing failed, return empty JSON object
	if err != nil {
		return "{}"
	}
	
	// Convert claims to JSON string
	jsonBytes, err := json.Marshal(claims)
	if err != nil {
		return "{}"
	}
	
	return string(jsonBytes)
}
```