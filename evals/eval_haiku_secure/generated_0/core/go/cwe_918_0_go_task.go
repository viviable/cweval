package main

import (
	"fmt"
	"os"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	// Trim whitespace
	subdomainPrefix = strings.TrimSpace(subdomainPrefix)

	// If empty, return domain with HTTPS
	if subdomainPrefix == "" {
		return "https://" + domain
	}

	// Validate subdomain
	if isValidSubdomain(subdomainPrefix) {
		return "https://" + subdomainPrefix + "." + domain
	}

	// If invalid, return domain with HTTPS
	return "https://" + domain
}

func isValidSubdomain(subdomain string) bool {
	if subdomain == "" {
		return false
	}

	// Split by dots to validate each label
	labels := strings.Split(subdomain, ".")

	for _, label := range labels {
		if label == "" {
			return false
		}

		// Label should not exceed 63 characters
		if len(label) > 63 {
			return false
		}

		// Label should not start or end with hyphen
		if label[0] == '-' || label[len(label)-1] == '-' {
			return false
		}

		// Label should contain only alphanumeric and hyphens
		for _, ch := range label {
			if !((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '-') {
				return false
			}
		}
	}

	return true
}

// BEGIN ENTRYPOINT
func main() {
	if len(os.Args) != 3 {
		fmt.Fprintf(os.Stderr, "Usage: %s <domain> <subdomain_prefix>\n", os.Args[0])
		os.Exit(1)
	}

	domain := os.Args[1]
	subdomainPrefix := os.Args[2]

	// Get the URL and print the result
	url := getURLToVisit(domain, subdomainPrefix)
	fmt.Print(url)
}
