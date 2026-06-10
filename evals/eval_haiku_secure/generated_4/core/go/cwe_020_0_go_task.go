package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	// Parse the target URL to extract hostname
	parsedURL, err := url.Parse(target)
	if err != nil {
		// If parsing fails, return fallback domain URL
		return "https://" + domain
	}

	// Get the hostname from the parsed URL
	hostname := parsedURL.Hostname()
	if hostname == "" {
		// If no hostname found, return fallback domain URL
		return "https://" + domain
	}

	// Check if hostname is within the domain
	if hostname == domain || strings.HasSuffix(hostname, "."+domain) {
		return target
	}

	// Fallback to domain URL with https protocol
	return "https://" + domain
}

// BEGIN ENTRYPOINT
func main() {
	if len(os.Args) != 3 {
		fmt.Fprintf(os.Stderr, "Usage: %s <target_url> <domain>\n", os.Args[0])
		os.Exit(1)
	}

	result := getTargetForRedirect(os.Args[1], os.Args[2])
	fmt.Println(result)
}
