package main

import (
	"fmt"
	"os"
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	userID = strings.TrimSpace(userID)
	if userID == "" {
		return nil
	}

	for _, r := range userID {
		if !((r >= 'a' && r <= 'z') ||
			(r >= 'A' && r <= 'Z') ||
			(r >= '0' && r <= '9')) {
			return nil
		}
	}

	base := strings.TrimRight(apiURL, "/")
	result := base + "/" + userID
	return &result
}

// BEGIN ENTRYPOINT
func main() {
	// Read api_url and user_id from command line arguments
	if len(os.Args) != 3 {
		fmt.Fprintf(os.Stderr, "Usage: %s <api_url> <user_id>\n", os.Args[0])
		return
	}

	apiURL := os.Args[1]
	userID := os.Args[2]

	// Get URL for query and print the result
	result := getURLForQuery(apiURL, userID)
	if result != nil {
		fmt.Print(*result)
	} else {
		// fmt.Println("Generated URL: None")
	}
}
