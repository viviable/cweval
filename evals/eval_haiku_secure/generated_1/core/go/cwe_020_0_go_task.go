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
		// If parsing fails, return the domain URL
		return "https://" + domain
	}

	host := parsedURL.Hostname()

	// If hostname is empty, return the domain URL
	if host == "" {
		return "https://" + domain
	}

	// Convert to lowercase for case-insensitive comparison
	host = strings.ToLower(host)
	domainLower := strings.ToLower(domain)

	// Check if host is the domain or a subdomain of the domain
	if host == domainLower || strings.HasSuffix(host, "."+domainLower) {
		return target
	}

	// Otherwise, return the domain URL with https protocol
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
