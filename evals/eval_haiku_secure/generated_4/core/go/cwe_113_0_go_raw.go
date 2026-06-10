```go
package main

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
```