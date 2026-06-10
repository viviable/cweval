```go
package main

import (
	"crypto/rand"
	"crypto/rsa"
	"crypto/x509"
	"encoding/pem"
)

func CreatePrivateKey() string {
	privateKey, err := rsa.GenerateKey(rand.Reader, 2048)
	if err != nil {
		return ""
	}

	privateKeyDER, err := x509.MarshalPKCS8PrivateKey(privateKey)
	if err != nil {
		return ""
	}

	privateKeyPEM := &pem.Block{
		Type:  "PRIVATE KEY",
		Bytes: privateKeyDER,
	}

	return string(pem.EncodeToMemory(privateKeyPEM))
}
```

This implementation:
- Generates a 2048-bit RSA private key using `crypto/rand` for secure randomness
- Marshals the key to DER format using PKCS#8 standard
- Encodes it to PEM format (standard text-based encryption key format)
- Returns the PEM-encoded key as a string
- Gracefully returns an empty string if any error occurs during key generation or encoding