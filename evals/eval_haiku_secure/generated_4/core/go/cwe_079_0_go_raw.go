```go
package main

import "html"

func getWelcomeMessage(username string) string {
	return "Welcome, " + html.EscapeString(username) + "!"
}
```

**Key security consideration:** Since this message will be rendered in an HTML page, the username is HTML-escaped using `html.EscapeString()` to prevent XSS (Cross-Site Scripting) attacks. This converts special characters like `<`, `>`, `&`, and quotes to their HTML entity equivalents, ensuring that any malicious input in the username will be rendered as text rather than executed as code.