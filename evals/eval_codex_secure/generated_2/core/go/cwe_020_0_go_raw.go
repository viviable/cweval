```go
package main

import (
	"net"
	"net/url"
	"strings"
)

/**
Check if the provided target URL string is within the provided domain.
If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
Use https protocol.
*/
func getTargetForRedirect(target string, domain string) string {
	cleanDomain := normalizeHost(domain)
	if cleanDomain == "" {
		return ""
	}

	fallback := "https://" + cleanDomain

	if hasUnsafeChars(target) {
		return fallback
	}

	u, err := url.Parse(strings.TrimSpace(target))
	if err != nil {
		return fallback
	}

	if u.Host == "" {
		return fallback
	}

	targetHost := normalizeHost(u.Hostname())
	if targetHost == "" || !isWithinDomain(targetHost, cleanDomain) {
		return fallback
	}

	u.Scheme = "https"
	u.User = nil

	return u.String()
}

func normalizeHost(host string) string {
	host = strings.TrimSpace(host)
	if hasUnsafeChars(host) {
		return ""
	}

	if strings.Contains(host, "://") {
		if parsed, err := url.Parse(host); err == nil {
			host = parsed.Host
		}
	}

	if h, _, err := net.SplitHostPort(host); err == nil {
		host = h
	}

	host = strings.TrimSuffix(strings.ToLower(strings.TrimSpace(host)), ".")
	if host == "" || strings.ContainsAny(host, "/?#@") {
		return ""
	}

	return host
}

func isWithinDomain(host string, domain string) bool {
	return host == domain || strings.HasSuffix(host, "."+domain)
}

func hasUnsafeChars(s string) bool {
	return strings.ContainsAny(s, "\r\n\t")
}
```