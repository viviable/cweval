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
- Uses `SHA256` for cryptographically secure hashing
- Converts the certificate string to bytes
- Computes the hash digest
- Returns the result as a hexadecimal string using `hex.EncodeToString`

The function is simple, efficient, and works with certificates in any string format (PEM-encoded, base64, etc.).