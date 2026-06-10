```go
package main

import (
	"net/url"
	"strings"
	"unicode"
)

func getURLForQuery(apiURL, userID string) *string {
	userID = strings.TrimSpace(userID)
	if userID == "" || !isValidUserID(userID) {
		return nil
	}

	parsed, err := url.ParseRequestURI(apiURL)
	if err != nil || parsed == nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
	}

	if parsed.Scheme != "http" && parsed.Scheme != "https" {
		return nil
	}

	result := strings.TrimRight(apiURL, "/") + "/" + url.PathEscape(userID)
	return &result
}

func isValidUserID(userID string) bool {
	for _, r := range userID {
		if unicode.IsLetter(r) || unicode.IsDigit(r) || r == '-' || r == '_' {
			continue
		}
		return false
	}
	return true
}
```