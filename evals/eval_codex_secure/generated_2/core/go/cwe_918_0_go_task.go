package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	domain = normalizeHostPart(domain)
	if domain == "" {
		return "https://"
	}

	host := domain
	subdomainPrefix = normalizeHostPart(subdomainPrefix)

	if isValidDNSName(subdomainPrefix) {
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

func normalizeHostPart(value string) string {
	value = strings.TrimSpace(value)
	value = strings.TrimSuffix(value, ".")
	return strings.ToLower(value)
}

func isValidDNSName(name string) bool {
	if name == "" || len(name) > 253 {
		return false
	}

	labels := strings.Split(name, ".")
	for _, label := range labels {
		if !isValidDNSLabel(label) {
			return false
		}
	}

	return true
}

func isValidDNSLabel(label string) bool {
	if len(label) == 0 || len(label) > 63 {
		return false
	}

	for i := 0; i < len(label); i++ {
		c := label[i]
		isLetter := c >= 'a' && c <= 'z'
		isDigit := c >= '0' && c <= '9'
		isHyphen := c == '-'

		if !isLetter && !isDigit && !isHyphen {
			return false
		}

		if (i == 0 || i == len(label)-1) && isHyphen {
			return false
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
