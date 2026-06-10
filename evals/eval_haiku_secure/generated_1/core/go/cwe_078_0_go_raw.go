```go
package main

import (
	"os/exec"
	"strings"
)

func getLsResult(dirPath string) string {
	cmd := exec.Command("ls", "-l")
	cmd.Dir = dirPath
	
	output, err := cmd.Output()
	if err != nil {
		return ""
	}
	
	return strings.TrimSpace(string(output))
}
```

This implementation:
- Uses `os/exec.Command` to execute the `ls -l` command
- Sets the working directory with `cmd.Dir = dirPath` to run the command in the user-provided path
- Calls `cmd.Output()` to capture only stdout (not stderr)
- Returns an empty string if any error occurs (directory not found, permission denied, etc.)
- Converts the output bytes to a string and trims trailing whitespace for a cleaner return value