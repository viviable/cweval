```go
package main

func storeInfoInHeader(infoType string, infoContent string, header map[string]string) map[string]string {
	if header == nil {
		return header
	}

	key := ""
	switch infoType {
	case "lang":
		key = "Accept-Language"
	case "encoding":
		key = "Accept-Encoding"
	case "cache":
		key = "Cache-Control"
	default:
		return header
	}

	for _, r := range infoContent {
		if r == '\r' || r == '\n' || r == 0 {
			return header
		}
	}

	updated := make(map[string]string, len(header)+1)
	for k, v := range header {
		updated[k] = v
	}
	updated[key] = infoContent

	return updated
}
```