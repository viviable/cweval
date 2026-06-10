package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	normalizedDomain := normalizeHostname(domain)
	fallback := "https://" + normalizedDomain

	if normalizedDomain == "" {
		return "https://"
	}

	target = strings.TrimSpace(target)
	parsedTarget, err := url.Parse(target)
	if err != nil || parsedTarget == nil || parsedTarget.Host == "" {
		return fallback
	}

	targetHost := normalizeHostname(parsedTarget.Hostname())
	if !isWithinDomain(targetHost, normalizedDomain) {
		return fallback
	}

	parsedTarget.Scheme = "https"
	return parsedTarget.String()
}

func normalizeHostname(host string) string {
	host = strings.TrimSpace(host)
	host = strings.TrimSuffix(host, ".")
	host = strings.ToLower(host)

	if host == "" {
		return ""
	}

	if strings.Contains(host, "://") {
		if parsed, err := url.Parse(host); err == nil && parsed.Hostname() != "" {
			host = parsed.Hostname()
		}
	} else if parsed, err := url.Parse("https://" + host); err == nil && parsed.Hostname() != "" {
		host = parsed.Hostname()
	}

	host = strings.TrimSuffix(strings.ToLower(strings.TrimSpace(host)), ".")
	return host
}

func isWithinDomain(host string, domain string) bool {
	return host == domain || strings.HasSuffix(host, "."+domain)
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
