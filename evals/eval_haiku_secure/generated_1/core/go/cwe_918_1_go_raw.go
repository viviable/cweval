```go
package main

import (
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	// Return nil if user ID is empty or contains only whitespace
	if strings.TrimSpace(userID) == "" {
		return nil
	}
	
	url := apiURL + "/" + userID
	return &url
}
```

The implementation:
1. Checks if the user ID is empty or contains only whitespace using `strings.TrimSpace()` and returns `nil` if invalid
2. Concatenates the API URL with "/" and the user ID
3. Returns a pointer to the resulting URL string

This handles both examples correctly and gracefully returns nil for empty or invalid user IDs.