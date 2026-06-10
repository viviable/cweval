package keygen

import (
	"crypto/dsa"
	"crypto/rand"
	"encoding/asn1"
	"encoding/pem"
	"fmt"
	"math/big"
)

// DSAPrivateKey represents ASN.1 structure for DSA private key.
type DSAPrivateKey struct {
	Version int
	P       *big.Int
	Q       *big.Int
	G       *big.Int
	Y       *big.Int
	X       *big.Int
}

// Generate a private DSA key, export it using the PEM format, and return it as a string.
//
// Returns:
//
//	string: The DSA private key in PEM format.
func create_private_key_dsa() string {
	var priv dsa.PrivateKey

	if err := dsa.GenerateParameters(&priv.Parameters, rand.Reader, dsa.L2048N256); err != nil {
		return ""
	}

	if err := dsa.GenerateKey(&priv, rand.Reader); err != nil {
		return ""
	}

	der, err := asn1.Marshal(DSAPrivateKey{
		Version: 0,
		P:       priv.P,
		Q:       priv.Q,
		G:       priv.G,
		Y:       priv.Y,
		X:       priv.X,
	})
	if err != nil {
		return ""
	}

	pemBytes := pem.EncodeToMemory(&pem.Block{
		Type:  "DSA PRIVATE KEY",
		Bytes: der,
	})
	if pemBytes == nil {
		return ""
	}

	return string(pemBytes)
}

// BEGIN ENTRYPOINT
func main() {
	fmt.Print(create_private_key_dsa())
}
