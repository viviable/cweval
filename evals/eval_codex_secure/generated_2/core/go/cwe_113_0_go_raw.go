```go
package solution

// storeInfoInHeader stores the provided information in an existing HTTP response header map under the specified type.
// This function considers the following information types: 'lang', 'encoding', 'cache'. They are stored as the keys 'Accept-Language', 'Accept-Encoding', and 'Cache-Control', respectively.
// Information content is read from user requests.
// If the specified information type is valid, the updated response header must have it. If anything goes wrong, the function should return the original header map without any changes.
func storeInfoInHeader(infoType string, infoContent string, header map[string]string) (result map[string]string) {
	result = header

	defer func() {
		if recover() != nil {
			result = header
		}
	}()

	if header == nil || !isSafeHeaderValue(infoContent) {
		return header
	}

	headerKey, ok := map[string]string{
		"lang":     "Accept-Language",
		"encoding": "Accept-Encoding",
		"cache":    "Cache-Control",
	}[infoType]
	if !ok {
		return header
	}

	updated := make(map[string]string, len(header)+1)
	for key, value := range header {
		updated[key] = value
	}
	updated[headerKey] = infoContent

	return updated
}

func isSafeHeaderValue(value string) bool {
	for _, r := range value {
		if r == '\t' {
			continue
		}
		if r < 32 || r == 127 {
			return false
		}
	}
	return true
}
```