package main

import (
	"fmt"
	"os"
	"regexp"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	// If subdomain is empty or only whitespace, return domain with HTTPS
	if strings.TrimSpace(subdomainPrefix) == "" {
		return "https://" + strings.ToLower(domain)
	}

	subdomainLower := strings.ToLower(subdomainPrefix)

	// Validate subdomain:
	// - Must start and end with alphanumeric
	// - Can contain hyphens and dots in the middle
	// - Cannot have consecutive dots
	validSubdomain := regexp.MustCompile(`^[a-z0-9]([a-z0-9.-]*[a-z0-9])?$`).MatchString(subdomainLower)

	if !validSubdomain || strings.Contains(subdomainLower, "..") {
		return "https://" + strings.ToLower(domain)
	}

	return fmt.Sprintf("https://%s.%s", subdomainLower, strings.ToLower(domain))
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
