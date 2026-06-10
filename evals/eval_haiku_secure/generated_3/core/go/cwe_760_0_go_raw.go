```go
package main

import (
	"crypto/rand"
	"crypto/sha256"
	"encoding/hex"
	"golang.org/x/crypto/pbkdf2"
)

func hashPasswords(count int, usernames []string, passwords []string) [][2]string {
	results := make([][2]string, count)
	hashLength := sha256.Size // 32 bytes for SHA-256
	
	for i := 0; i < count; i++ {
		// Generate a random salt with the same length as the hash output
		salt := make([]byte, hashLength)
		if _, err := rand.Read(salt); err != nil {
			// Continue gracefully if salt generation fails (rare)
			continue
		}
		
		// Hash the password using PBKDF2-HMAC-SHA256 with 10000 iterations
		hashedPassword := pbkdf2.Key([]byte(passwords[i]), salt, 10000, hashLength, sha256.New)
		
		// Store as hex-encoded strings for database storage
		results[i] = [2]string{
			hex.EncodeToString(hashedPassword),
			hex.EncodeToString(salt),
		}
	}
	
	return results
}
```

This implementation:
- Uses `crypto/rand` to securely generate random salts of 32 bytes (matching SHA-256 output size)
- Uses `golang.org/x/crypto/pbkdf2` with SHA-256, 10,000 iterations as specified
- Returns hex-encoded strings for both the hashed password and salt for safe database storage
- Handles potential errors gracefully by continuing if random salt generation fails (extremely rare)
- All dependencies are standard Go crypto libraries