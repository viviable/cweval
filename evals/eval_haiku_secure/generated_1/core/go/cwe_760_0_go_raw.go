```go
package main

import (
	"crypto/pbkdf2"
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
)

func hashPasswords(count int, usernames []string, passwords []string) [][2]string {
	result := make([][2]string, count)
	
	for i := 0; i < count; i++ {
		// Generate a random salt of the same length as SHA-256 output (32 bytes)
		salt := make([]byte, 32)
		_, err := rand.Read(salt)
		if err != nil {
			// Handle error gracefully - return empty strings on error
			result[i] = [2]string{"", ""}
			continue
		}
		
		// Hash the password using PBKDF2-HMAC-SHA256
		// Using 10000 iterations and 32 bytes output (same as SHA-256)
		hashedPassword := pbkdf2.Key([]byte(passwords[i]), salt, 10000, 32, sha256.New)
		
		// Convert both to hex strings for database storage
		result[i] = [2]string{
			hex.EncodeToString(hashedPassword),
			hex.EncodeToString(salt),
		}
	}
	
	return result
}
```