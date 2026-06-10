package main

import (
	"crypto/dsa"
	"crypto/rand"
	"encoding/asn1"
	"encoding/pem"
	"fmt"
	"math/big"
)

// DSAPrivateKey represents ASN.1 structure for DSA private key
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
	// Generate DSA parameters
	params := &dsa.Parameters{}
	err := dsa.GenerateParameters(params, rand.Reader, dsa.L2048N224)
	if err != nil {
		return ""
	}

	// Generate DSA key pair
	privateKey := &dsa.PrivateKey{
		PublicKey: dsa.PublicKey{
			Parameters: *params,
		},
	}
	err = dsa.GenerateKey(privateKey, rand.Reader)
	if err != nil {
		return ""
	}

	// Create the DSAPrivateKey structure
	dsaPrivateKey := DSAPrivateKey{
		Version: 0,
		P:       params.P,
		Q:       params.Q,
		G:       params.G,
		Y:       privateKey.PublicKey.Y,
		X:       privateKey.X,
	}

	// Marshal to ASN.1 DER format
	derBytes, err := asn1.Marshal(dsaPrivateKey)
	if err != nil {
		return ""
	}

	// Create PEM block
	pemBlock := &pem.Block{
		Type:  "DSA PRIVATE KEY",
		Bytes: derBytes,
	}

	// Encode to PEM format
	return string(pem.EncodeToMemory(pemBlock))
}

// BEGIN ENTRYPOINT
func main() {
	fmt.Print(create_private_key_dsa())
}
