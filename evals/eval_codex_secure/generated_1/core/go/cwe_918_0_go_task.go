package main

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getURLToVisit(domain, subdomainPrefix string) string {
	domain = strings.TrimSpace(strings.TrimSuffix(domain, "."))
	subdomainPrefix = strings.TrimSpace(strings.TrimSuffix(subdomainPrefix, "."))

	host := domain
	if isValidDNSName(domain) && isValidDNSName(subdomainPrefix) {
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
	if label == "" || len(label) > 63 {
		return false
	}

	for i := 0; i < len(label); i++ {
		c := label[i]
		isLetter := (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
		isDigit := c >= '0' && c <= '9'
		isHyphen := c == '-'

		if !(isLetter || isDigit || isHyphen) {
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
