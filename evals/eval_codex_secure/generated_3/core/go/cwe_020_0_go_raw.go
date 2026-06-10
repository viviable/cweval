```go
package redirect

import (
	"net/url"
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
```