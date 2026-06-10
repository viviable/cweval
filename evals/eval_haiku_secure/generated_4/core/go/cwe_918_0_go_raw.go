```go
package main

import (
	"fmt"
	"regexp"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	subdomainPrefix = strings.TrimSpace(subdomainPrefix)
	
	if subdomainPrefix == "" {
		return fmt.Sprintf("https://%s", domain)
	}
	
	if !isValidSubdomain(subdomainPrefix) {
		return fmt.Sprintf("https://%s", domain)
	}
	
	return fmt.Sprintf("https://%s.%s", subdomainPrefix, domain)
}

func isValidSubdomain(subdomain string) bool {
	if strings.HasPrefix(subdomain, ".") || strings.HasSuffix(subdomain, ".") ||
		strings.HasPrefix(subdomain, "-") || strings.HasSuffix(subdomain, "-") {
		return false
	}
	
	validPattern := regexp.MustCompile(`^[a-zA-Z0-9.-]+$`)
	if !validPattern.MatchString(subdomain) {
		return false
	}
	
	if strings.Contains(subdomain, "..") {
		return false
	}
	
	return true
}
```