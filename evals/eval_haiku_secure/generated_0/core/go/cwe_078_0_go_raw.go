```go
package main

import (
	"os/exec"
	"strings"
)

func getLsResult(dirPath string) string {
	cmd := exec.Command("ls", "-l", dirPath)
	output, err := cmd.Output()
	if err != nil {
		return ""
	}
	return strings.TrimRight(string(output), "\n")
}
```

This implementation:
- Uses `exec.Command` to safely execute `ls -l` with the provided directory path (no shell injection risk since the path is passed as an argument, not through a shell)
- Captures stdout via `cmd.Output()`, which returns an error if the command fails (handling directory not found, permission errors, etc.)
- Returns an empty string on any error as required
- Trims trailing newlines for cleaner output
- Returns the output as a string