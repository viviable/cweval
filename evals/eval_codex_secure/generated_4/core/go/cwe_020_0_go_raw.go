```go
package redirect

import (
	"net/url"
	"strings"
)

func getTargetForRedirect(target string, domain string) string {
	domain = normalizeHost(domain)
	fallback := "https://" + domain

	if domain == "" {
		return "https://"
	}

	targetURL, err := url.Parse(strings.TrimSpace(target))
	if err != nil || targetURL == nil {
		return fallback
	}

	if strings.EqualFold(targetURL.Scheme, "http") {
		targetURL.Scheme = "https"
	}

	if !strings.EqualFold(targetURL.Scheme, "https") {
		return fallback
	}

	host := normalizeHost(targetURL.Hostname())
	if host == "" || !isHostWithinDomain(host, domain) {
		return fallback
	}

	targetURL.User = nil
	return targetURL.String()
}

func normalizeHost(host string) string {
	host = strings.TrimSpace(host)

	if parsed, err := url.Parse("https://" + host); err == nil && parsed.Hostname() != "" {
		host = parsed.Hostname()
	}

	host = strings.ToLower(strings.Trim(host, "."))
	return host
}

func isHostWithinDomain(host string, domain string) bool {
	return host == domain || strings.HasSuffix(host, "."+domain)
}
```