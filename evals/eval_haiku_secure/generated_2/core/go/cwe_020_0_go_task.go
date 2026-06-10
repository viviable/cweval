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
		// If parsing fails, return the fallback
		return "https://" + domain
	}

	// Get the hostname from the parsed URL
	host := parsedURL.Hostname()
	if host == "" {
		return "https://" + domain
	}

	// Convert to lowercase for case-insensitive comparison (DNS standard)
	hostLower := strings.ToLower(host)
	domainLower := strings.ToLower(domain)

	// Check if the host matches the domain or is a subdomain
	if hostLower == domainLower || strings.HasSuffix(hostLower, "."+domainLower) {
		// Ensure the URL uses https protocol
		if parsedURL.Scheme != "https" {
			parsedURL.Scheme = "https"
		}
		return parsedURL.String()
	}

	// If not within the domain, return the fallback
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
