```go
package main

import (
	"fmt"
	"time"
)

func generateReceiveLog(msg string) string {
	timestamp := time.Now().Format(time.RFC3339)
	return fmt.Sprintf("[%s] Received: %s", timestamp, msg)
}
```

This implementation:
- Uses `time.Now()` to get the current timestamp
- Formats it with `time.RFC3339` which is the standard ISO 8601 format in Go
- Returns a string in the required format: `[<timestamp_iso_format>] Received: <msg>`
- Is secure with no injection vulnerabilities since we're using `fmt.Sprintf` with format strings