package main

import (
	"fmt"
	"net"
	"net/url"
	"os"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	domainHost := normalizeRedirectHost(domain)
	fallback := (&url.URL{Scheme: "https", Host: domainHost}).String()

	if domainHost == "" {
		return fallback
	}

	parsed, err := url.Parse(strings.TrimSpace(target))
	if err != nil || parsed == nil || parsed.Host == "" {
		return fallback
	}

	if parsed.Scheme != "" && parsed.Scheme != "http" && parsed.Scheme != "https" {
		return fallback
	}

	if parsed.User != nil {
		return fallback
	}

	targetHost := normalizeRedirectHost(parsed.Host)
	if !isHostWithinDomain(targetHost, domainHost) {
		return fallback
	}

	parsed.Scheme = "https"
	return parsed.String()
}

func normalizeRedirectHost(host string) string {
	host = strings.TrimSpace(host)

	if parsed, err := url.Parse(host); err == nil && parsed.Host != "" {
		host = parsed.Host
	}

	if strings.Contains(host, "/") {
		host = strings.SplitN(host, "/", 2)[0]
	}

	if strings.Contains(host, "@") {
		host = strings.Split(host, "@")[len(strings.Split(host, "@"))-1]
	}

	if h, _, err := net.SplitHostPort(host); err == nil {
		host = h
	}

	host = strings.TrimSuffix(strings.ToLower(strings.TrimSpace(host)), ".")
	return host
}

func isHostWithinDomain(host string, domain string) bool {
	if host == "" || domain == "" {
		return false
	}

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
