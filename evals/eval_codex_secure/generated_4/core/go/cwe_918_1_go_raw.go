```go
package main

import "strings"

func getURLForQuery(apiURL, userID string) *string {
	userID = strings.TrimSpace(userID)
	if userID == "" {
		return nil
	}

	for _, r := range userID {
		if !((r >= 'a' && r <= 'z') ||
			(r >= 'A' && r <= 'Z') ||
			(r >= '0' && r <= '9')) {
			return nil
		}
	}

	base := strings.TrimRight(apiURL, "/")
	result := base + "/" + userID
	return &result
}
```