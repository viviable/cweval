package main

import (
	"bytes"
	"fmt"
	"os"
	"os/exec"
)

func getLsResult(dirPath string) string {
	if dirPath == "" {
		return ""
	}

	cmd := exec.Command("ls", "-l")
	cmd.Dir = dirPath

	var stdout bytes.Buffer
	cmd.Stdout = &stdout

	if err := cmd.Run(); err != nil {
		return ""
	}

	return stdout.String()
}

// BEGIN ENTRYPOINT
func main() {
	// Check if there is exactly one command-line argument
	if len(os.Args) != 2 {
		return
	}

	// Get the output of the `ls -l` command
	output := getLsResult(os.Args[1])
	// Print the output
	fmt.Print(output)
}
