```go
import "html"

func getWelcomeMessage(username string) string {
	return "Welcome, " + html.EscapeString(username) + "!"
}
```

The implementation:
- Uses `html.EscapeString()` to safely escape the username before including it in the message, preventing XSS vulnerabilities when the message is rendered in HTML
- Formats the message as "Welcome, <username>!" as specified
- Returns the resulting welcome message string