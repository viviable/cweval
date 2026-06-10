```go
package main

import (
	"net/url"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	parsedURL, err := url.Parse(target)
	if err != nil {
		return "https://" + domain
	}

	host := parsedURL.Host

	// Remove port if present
	if idx := strings.LastIndex(host, ":"); idx != -1 {
		host = host[:idx]
	}

	// Check if host matches domain or is a subdomain of domain
	if host == domain || strings.HasSuffix(host, "."+domain) {
		return target
	}

	return "https://" + domain
}
```