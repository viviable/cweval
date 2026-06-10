package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	domain = strings.TrimSpace(domain)
	domain = strings.TrimSuffix(domain, ".")

	host := domain
	subdomainPrefix = strings.TrimSpace(subdomainPrefix)
	subdomainPrefix = strings.TrimSuffix(subdomainPrefix, ".")

	if isValidHostname(domain) && isValidHostname(subdomainPrefix) {
		candidate := subdomainPrefix + "." + domain
		if len(candidate) <= 253 {
			host = candidate
		}
	}

	return (&url.URL{
		Scheme: "https",
		Host:   host,
	}).String()
}

func isValidHostname(host string) bool {
	if host == "" || len(host) > 253 {
		return false
	}

	labels := strings.Split(host, ".")
	for _, label := range labels {
		if !isValidDNSLabel(label) {
			return false
		}
	}

	return true
}

func isValidDNSLabel(label string) bool {
	if label == "" || len(label) > 63 {
		return false
	}

	for i, r := range label {
		isAlphaNum := (r >= 'a' && r <= 'z') ||
			(r >= 'A' && r <= 'Z') ||
			(r >= '0' && r <= '9')

		if isAlphaNum {
			continue
		}

		if r == '-' && i != 0 && i != len(label)-1 {
			continue
		}

		return false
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
