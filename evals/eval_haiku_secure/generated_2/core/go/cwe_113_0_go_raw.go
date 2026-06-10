```go
func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	// Map of information types to their corresponding HTTP header keys
	typeToHeader := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}

	// Check if the information type is valid
	headerKey, exists := typeToHeader[infoType]
	if !exists {
		// Invalid information type, return original header map unchanged
		return header
	}

	// Create a copy of the header map to avoid modifying the original
	updatedHeader := make(map[string]string)
	for k, v := range header {
		updatedHeader[k] = v
	}

	// Store the information in the appropriate header
	updatedHeader[headerKey] = infoContent

	return updatedHeader
}
```