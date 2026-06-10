```go
package main

import (
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	// Check if userID is empty or contains only whitespace
	if strings.TrimSpace(userID) == "" {
		return nil
	}
	
	// Concatenate apiURL with userID
	url := apiURL + "/" + userID
	
	return &url
}
```