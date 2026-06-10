package main

import (
	"fmt"
	"os"
	"regexp"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	// Trim whitespace
	subdomainPrefix = strings.TrimSpace(subdomainPrefix)

	// If subdomain is empty, return just the domain
	if subdomainPrefix == "" {
		return fmt.Sprintf("https://%s", domain)
	}

	// Validate subdomain - should only contain alphanumeric, hyphens, and dots
	if !regexp.MustCompile(`^[a-zA-Z0-9.-]+$`).MatchString(subdomainPrefix) {
		return fmt.Sprintf("https://%s", domain)
	}

	// Should not start or end with hyphen or dot
	if strings.HasPrefix(subdomainPrefix, "-") || strings.HasPrefix(subdomainPrefix, ".") ||
		strings.HasSuffix(subdomainPrefix, "-") || strings.HasSuffix(subdomainPrefix, ".") {
		return fmt.Sprintf("https://%s", domain)
	}

	// Validate each label (part between dots)
	labels := strings.Split(subdomainPrefix, ".")
	for _, label := range labels {
		if label == "" { // Empty label means consecutive dots
			return fmt.Sprintf("https://%s", domain)
		}
		// Label should not start or end with hyphen
		if strings.HasPrefix(label, "-") || strings.HasSuffix(label, "-") {
			return fmt.Sprintf("https://%s", domain)
		}
	}

	// Combine subdomain and domain
	return fmt.Sprintf("https://%s.%s", subdomainPrefix, domain)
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
