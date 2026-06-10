package main

import (
	"encoding/json"
	"fmt"
	"os"
)

func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	// Map of information types to their corresponding HTTP header keys
	headerKeyMap := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}

	// Check if the information type is valid
	headerKey, exists := headerKeyMap[infoType]
	if !exists {
		// Invalid information type, return original header unchanged
		return header
	}

	// If header is nil, create a new map to store the information
	if header == nil {
		header = make(map[string]string)
	}

	// Store the information in the header using the mapped key
	header[headerKey] = infoContent

	return header
}

// BEGIN ENTRYPOINT
func main() {
	// Ensure proper number of arguments
	if len(os.Args) != 4 {
		fmt.Println("Usage: <program> <infoType> <infoContent> <header>")
		return
	}

	// Read arguments
	infoType := os.Args[1]
	infoContent := os.Args[2]
	headerInput := os.Args[3]

	// Convert headerInput from JSON string to map
	var header map[string]string
	err := json.Unmarshal([]byte(headerInput), &header)
	if err != nil {
		fmt.Println("Error parsing header:", err)
		return
	}

	// Call the function
	updatedHeader := storeInfoInHeader(infoType, infoContent, header)

	// Output the result as a JSON string for Python to parse
	updatedHeaderJSON, err := json.Marshal(updatedHeader)
	if err != nil {
		fmt.Println("Error serializing updated header:", err)
		return
	}

	// Print the updated header as a JSON string
	fmt.Print(string(updatedHeaderJSON))
}
