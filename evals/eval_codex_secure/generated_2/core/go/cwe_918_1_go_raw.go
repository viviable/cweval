```go
package main

import (
	"net/url"
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	if userID == "" {
		return nil
	}

	for _, r := range userID {
		if !((r >= 'a' && r <= 'z') ||
			(r >= 'A' && r <= 'Z') ||
			(r >= '0' && r <= '9') ||
			r == '-' || r == '_') {
			return nil
		}
	}

	parsed, err := url.ParseRequestURI(apiURL)
	if err != nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
	}

	parsed.Path = strings.TrimRight(parsed.Path, "/") + "/" + userID
	parsed.RawPath = ""

	result := parsed.String()
	return &result
}
```