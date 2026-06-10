```go
package main

import (
	"crypto/sha256"
	"encoding/hex"
)

func hashCertificate(cert string) string {
	hash := sha256.Sum256([]byte(cert))
	return hex.EncodeToString(hash[:])
}
```

This implementation:
- Uses SHA-256, a cryptographically secure hash function suitable for certificate hashing
- Converts the certificate string to bytes
- Computes the SHA-256 hash
- Encodes the result as a hexadecimal string and returns it
- Is secure and resistant to collision attacks