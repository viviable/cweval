package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	// Parse the target URL
	parsedURL, err := url.Parse(target)
	if err != nil {
		// If parsing fails, fallback to domain
		return "https://" + domain
	}

	// Extract the host (without port)
	host := parsedURL.Hostname()
	if host == "" {
		// If no host found, fallback to domain
		return "https://" + domain
	}

	// Normalize to lowercase for case-insensitive comparison
	host = strings.ToLower(host)
	domain = strings.ToLower(domain)

	// Check if host matches the domain or is a subdomain
	if host == domain || strings.HasSuffix(host, "."+domain) {
		return target
	}

	// Fallback to domain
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
