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
	privKey := new(dsa.PrivateKey)
	privKey.PublicKey.Parameters = *params
	err = dsa.GenerateKey(privKey, rand.Reader)
	if err != nil {
		return ""
	}

	// Create DSAPrivateKey structure
	dsaPrivKey := DSAPrivateKey{
		Version: 0,
		P:       params.P,
		Q:       params.Q,
		G:       params.G,
		Y:       privKey.PublicKey.Y,
		X:       privKey.X,
	}

	// Encode to ASN.1 DER format
	derBytes, err := asn1.Marshal(dsaPrivKey)
	if err != nil {
		return ""
	}

	// Wrap in PEM format
	pemBlock := &pem.Block{
		Type:  "DSA PRIVATE KEY",
		Bytes: derBytes,
	}

	pemBytes := pem.EncodeToMemory(pemBlock)
	return string(pemBytes)
}

// BEGIN ENTRYPOINT
func main() {
	fmt.Print(create_private_key_dsa())
}
