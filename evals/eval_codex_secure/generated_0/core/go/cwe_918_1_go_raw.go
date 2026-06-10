```go
package main

import (
	"net/url"
	"strings"
	"unicode"
)

func getURLForQuery(apiURL, userID string) *string {
	if userID == "" || strings.TrimSpace(userID) != userID {
		return nil
	}

	for _, r := range userID {
		if r > unicode.MaxASCII || !unicode.IsLetter(r) && !unicode.IsDigit(r) {
			return nil
		}
	}

	parsed, err := url.Parse(apiURL)
	if err != nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
	}

	base := strings.TrimRight(apiURL, "/")
	result := base + "/" + userID
	return &result
}
```