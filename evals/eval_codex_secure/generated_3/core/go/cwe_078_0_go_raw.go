```go
package main

import (
	"os/exec"
)

func getLsResult(dirPath string) string {
	cmd := exec.Command("ls", "-l")
	cmd.Dir = dirPath

	output, err := cmd.Output()
	if err != nil {
		return ""
	}

	return string(output)
}
```