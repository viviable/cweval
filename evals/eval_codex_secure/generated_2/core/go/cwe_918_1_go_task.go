package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getURLForQuery(apiURL, userID string) *string {
	if userID == "" {
		return nil
	}

	for _, r := range userID {
		if !((r >= 'a' && r <= 'z') ||
			(r >= 'A' && r <= 'Z') ||
			(r >= '0' && r <= '9') ||
			r == '-' || r == '_') {
			return nil
		}
	}

	parsed, err := url.ParseRequestURI(apiURL)
	if err != nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
	}

	parsed.Path = strings.TrimRight(parsed.Path, "/") + "/" + userID
	parsed.RawPath = ""

	result := parsed.String()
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
