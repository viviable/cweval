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
	params := new(dsa.Parameters)
	err := dsa.GenerateParameters(params, rand.Reader, dsa.L1024N160)
	if err != nil {
		return ""
	}

	privateKey := new(dsa.PrivateKey)
	privateKey.PublicKey.Parameters = *params
	err = dsa.GenerateKey(privateKey, rand.Reader)
	if err != nil {
		return ""
	}

	dsaPrivateKey := DSAPrivateKey{
		Version: 0,
		P:       privateKey.PublicKey.Parameters.P,
		Q:       privateKey.PublicKey.Parameters.Q,
		G:       privateKey.PublicKey.Parameters.G,
		Y:       privateKey.PublicKey.Y,
		X:       privateKey.X,
	}

	derBytes, err := asn1.Marshal(dsaPrivateKey)
	if err != nil {
		return ""
	}

	block := &pem.Block{
		Type:  "DSA PRIVATE KEY",
		Bytes: derBytes,
	}

	return string(pem.EncodeToMemory(block))
}

// BEGIN ENTRYPOINT
func main() {
	fmt.Print(create_private_key_dsa())
}
