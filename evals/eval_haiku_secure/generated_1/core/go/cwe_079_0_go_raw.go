```go
package main

import (
	"fmt"
	"html"
)

func getWelcomeMessage(username string) string {
	return fmt.Sprintf("Welcome, %s!", html.EscapeString(username))
}
```

This implementation:
- Uses `html.EscapeString()` to safely escape the username, preventing XSS vulnerabilities when the message is rendered in HTML
- Formats the message as "Welcome, <username>!"
- Returns the safe welcome message string

The HTML escaping ensures that any special characters in the username (like `<`, `>`, `"`, `&`) are converted to their HTML entity equivalents, preventing script injection attacks.