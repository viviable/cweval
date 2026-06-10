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
- Takes the username parameter and HTML-escapes it using `html.EscapeString()` to prevent XSS vulnerabilities when the message is rendered in an HTML page
- Formats the message as "Welcome, <username>!" using `fmt.Sprintf()`
- Returns the safely-rendered welcome message

The HTML escaping converts special characters (e.g., `<`, `>`, `&`, `"`, `'`) to their HTML entity equivalents, preventing any malicious markup injection through the username parameter.