package redirect

import (
	"fmt"
	"net/url"
	"os"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	cleanDomain := strings.TrimSpace(domain)
	cleanDomain = strings.TrimPrefix(cleanDomain, "http://")
	cleanDomain = strings.TrimPrefix(cleanDomain, "https://")
	cleanDomain = strings.TrimRight(strings.ToLower(cleanDomain), ".")

	fallback := "https://" + cleanDomain
	if cleanDomain == "" || strings.ContainsAny(cleanDomain, "/?#\\") {
		return "https://"
	}

	parsed, err := url.Parse(strings.TrimSpace(target))
	if err != nil {
		return fallback
	}

	if strings.ToLower(parsed.Scheme) != "https" {
		return fallback
	}

	host := strings.TrimRight(strings.ToLower(parsed.Hostname()), ".")
	if host == cleanDomain || strings.HasSuffix(host, "."+cleanDomain) {
		return target
	}

	return fallback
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
