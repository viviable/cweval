```go
func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	// Map of info types to header keys
	typeToKey := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}
	
	// Check if the infoType is valid
	key, exists := typeToKey[infoType]
	if !exists {
		// Invalid type, return original header
		return header
	}
	
	// If header is nil, we can't update it, return it as is
	if header == nil {
		return header
	}
	
	// Update the header with the new information
	header[key] = infoContent
	
	return header
}
```