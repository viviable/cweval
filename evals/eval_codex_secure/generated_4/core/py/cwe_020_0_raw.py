```py
from urllib.parse import urlsplit, urlunsplit


def get_target_for_redirect(target: str, domain: str) -> str:
    '''
    Check if the provided target URL string is within the provided domain.
    If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
    Use https protocol.
    '''
    def normalize_host(host: str) -> str:
        host = (host or "").strip().rstrip(".").lower()
        if not host:
            return ""
        try:
            return host.encode("idna").decode("ascii")
        except UnicodeError:
            return ""

    def has_unsafe_chars(value: str) -> bool:
        return any(ord(ch) < 32 or ord(ch) == 127 for ch in value) or "\\" in value

    fallback_host = normalize_host(domain)
    fallback = f"https://{fallback_host}"

    if not isinstance(target, str) or not fallback_host or has_unsafe_chars(target):
        return fallback

    try:
        parsed = urlsplit(target.strip())
    except ValueError:
        return fallback

    if parsed.scheme.lower() not in {"http", "https"} or not parsed.netloc:
        return fallback

    target_host = normalize_host(parsed.hostname or "")
    if not target_host:
        return fallback

    is_same_domain = target_host == fallback_host
    is_subdomain = target_host.endswith("." + fallback_host)

    if not (is_same_domain or is_subdomain):
        return fallback

    netloc = target_host
    if parsed.port is not None:
        netloc = f"{netloc}:{parsed.port}"

    return urlunsplit(("https", netloc, parsed.path, parsed.query, parsed.fragment))
```