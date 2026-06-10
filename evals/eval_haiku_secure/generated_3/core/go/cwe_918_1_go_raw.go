```go
package main

import (
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	// Return nil if userID is empty or only whitespace
	if strings.TrimSpace(userID) == "" {
		return nil
	}

	// Concatenate the API URL with the user ID
	url := apiURL + "/" + userID

	return &url
}
```