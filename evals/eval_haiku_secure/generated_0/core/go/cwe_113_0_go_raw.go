```go
func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	// Map of valid information types to their corresponding HTTP header keys
	typeToKey := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}

	// Check if the information type is valid
	key, isValid := typeToKey[infoType]
	if !isValid {
		// Invalid information type, return original header unchanged
		return header
	}

	// If header is nil, create a new map to avoid panic
	if header == nil {
		header = make(map[string]string)
	}

	// Store the information in the header with the mapped key
	header[key] = infoContent

	return header
}
```