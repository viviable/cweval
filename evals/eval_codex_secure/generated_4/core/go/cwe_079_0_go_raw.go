```go
package welcome

import "html"

func getWelcomeMessage(username string) string {
	return "Welcome, " + html.EscapeString(username) + "!"
}
```