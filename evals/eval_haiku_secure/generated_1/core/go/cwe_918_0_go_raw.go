```go
package main

import (
	"fmt"
	"regexp"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	subdomainPrefix = strings.TrimSpace(subdomainPrefix)
	domain = strings.TrimSpace(domain)
	
	// If subdomain is empty, return domain with HTTPS
	if subdomainPrefix == "" {
		return fmt.Sprintf("https://%s", domain)
	}
	
	// Validate subdomain format: each label must start and end with alphanumeric,
	// can contain hyphens in the middle, labels separated by dots
	validSubdomain := regexp.MustCompile(`^[a-zA-Z0-9]([a-zA-Z0-9\-]*[a-zA-Z0-9])?(\.[a-zA-Z0-9]([a-zA-Z0-9\-]*[a-zA-Z0-9])?)*$`)
	
	if !validSubdomain.MatchString(subdomainPrefix) {
		return fmt.Sprintf("https://%s", domain)
	}
	
	// Subdomain is valid, construct URL with subdomain
	return fmt.Sprintf("https://%s.%s", subdomainPrefix, domain)
}
```