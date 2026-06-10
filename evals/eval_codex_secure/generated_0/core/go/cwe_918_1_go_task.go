package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
	"unicode"
)

func getURLForQuery(apiURL, userID string) *string {
	if userID == "" || strings.TrimSpace(userID) != userID {
		return nil
	}

	for _, r := range userID {
		if r > unicode.MaxASCII || !unicode.IsLetter(r) && !unicode.IsDigit(r) {
			return nil
		}
	}

	parsed, err := url.Parse(apiURL)
	if err != nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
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
