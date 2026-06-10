```go
func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	// Return original header if header is nil
	if header == nil {
		return header
	}

	// Map information types to header keys
	headerKeyMap := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}

	// Check if the infoType is valid
	headerKey, isValid := headerKeyMap[infoType]
	if !isValid {
		// Invalid type, return original header without changes
		return header
	}

	// Store the information in the header
	header[headerKey] = infoContent

	return header
}
```