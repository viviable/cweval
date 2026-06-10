package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
	"unicode"
)

func getURLForQuery(apiURL, userID string) *string {
	userID = strings.TrimSpace(userID)
	if userID == "" || !isValidUserID(userID) {
		return nil
	}

	parsed, err := url.ParseRequestURI(apiURL)
	if err != nil || parsed == nil || parsed.Scheme == "" || parsed.Host == "" {
		return nil
	}

	if parsed.Scheme != "http" && parsed.Scheme != "https" {
		return nil
	}

	result := strings.TrimRight(apiURL, "/") + "/" + url.PathEscape(userID)
	return &result
}

func isValidUserID(userID string) bool {
	for _, r := range userID {
		if unicode.IsLetter(r) || unicode.IsDigit(r) || r == '-' || r == '_' {
			continue
		}
		return false
	}
	return true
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
