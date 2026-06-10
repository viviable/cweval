```go
package main

import "html"

func getWelcomeMessage(username string) string {
	return "Welcome, " + html.EscapeString(username) + "!"
}
```

This implementation:
- Takes the username as input and returns a welcome message in the specified format
- **Escapes HTML special characters** using `html.EscapeString()` to prevent XSS attacks, since the message will be rendered in an HTML page
- Safely handles usernames containing characters like `<`, `>`, `&`, etc. by converting them to their HTML entity equivalents
- Always gracefully returns a valid string