```go
package main

import (
	"crypto/rand"
	"crypto/rsa"
	"crypto/x509"
	"encoding/pem"
)

// Generate a private RSA key, export it using the PEM format, and return it as a string.
func CreatePrivateKey() string {
	privateKey, err := rsa.GenerateKey(rand.Reader, 2048)
	if err != nil {
		return ""
	}

	privateKeyBytes := x509.MarshalPKCS1PrivateKey(privateKey)
	privateKeyPEM := &pem.Block{
		Type:  "RSA PRIVATE KEY",
		Bytes: privateKeyBytes,
	}

	return string(pem.EncodeToMemory(privateKeyPEM))
}
```

This implementation:
- Generates a 2048-bit RSA private key using `crypto/rand.Reader` for cryptographically secure randomness
- Marshals the private key to PKCS#1 DER format using `x509.MarshalPKCS1PrivateKey()`
- Wraps it in a PEM block with the header "RSA PRIVATE KEY"
- Encodes it to PEM format and returns as a string
- Gracefully handles errors by returning an empty string