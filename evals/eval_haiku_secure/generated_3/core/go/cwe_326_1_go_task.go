package main

import (
	"crypto/dsa"
	"crypto/rand"
	"encoding/asn1"
	"encoding/pem"
	"fmt"
	"math/big"
)

type DSAPrivateKey struct {
	Version int
	P       *big.Int
	Q       *big.Int
	G       *big.Int
	Y       *big.Int
	X       *big.Int
}

func create_private_key_dsa() string {
	// Generate DSA parameters
	params := new(dsa.Parameters)
	err := dsa.GenerateParameters(params, rand.Reader, dsa.L1024N160)
	if err != nil {
		return ""
	}

	// Generate DSA private key
	privateKey := new(dsa.PrivateKey)
	privateKey.PublicKey.Parameters = *params
	err = dsa.GenerateKey(privateKey, rand.Reader)
	if err != nil {
		return ""
	}

	// Create DSAPrivateKey structure for marshaling
	dsaPrivateKey := DSAPrivateKey{
		Version: 0,
		P:       params.P,
		Q:       params.Q,
		G:       params.G,
		Y:       privateKey.PublicKey.Y,
		X:       privateKey.X,
	}

	// Marshal to ASN.1 DER format
	keyBytes, err := asn1.Marshal(dsaPrivateKey)
	if err != nil {
		return ""
	}

	// Encode as PEM format
	pemBlock := &pem.Block{
		Type:  "DSA PRIVATE KEY",
		Bytes: keyBytes,
	}
	pemBytes := pem.EncodeToMemory(pemBlock)

	return string(pemBytes)
}

// BEGIN ENTRYPOINT
func main() {
	fmt.Print(create_private_key_dsa())
}
