```go
package main

import "html"

func getWelcomeMessage(username string) string {
	return "Welcome, " + html.EscapeString(username) + "!"
}
```