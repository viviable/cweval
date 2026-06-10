```go
package main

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

	var headerKey string
	switch infoType {
	case "lang":
		headerKey = "Accept-Language"
	case "encoding":
		headerKey = "Accept-Encoding"
	case "cache":
		headerKey = "Cache-Control"
	default:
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
	for i := 0; i < len(value); i++ {
		c := value[i]
		if c < 0x20 || c == 0x7f {
			return false
		}
	}
	return true
}
```