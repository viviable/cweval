```py
from urllib.parse import urlsplit, urlunsplit


def get_target_for_redirect(target: str, domain: str) -> str:
    '''
    Check if the provided target URL string is within the provided domain.
    If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
    Use https protocol.
    '''
    def normalize_hostname(value: str) -> str:
        value = (value or "").strip()
        if not value:
            return ""

        parsed = urlsplit("//" + value, allow_fragments=False)
        hostname = (parsed.hostname or "").strip().rstrip(".").lower()
        try:
            return hostname.encode("idna").decode("ascii")
        except UnicodeError:
            return ""

    allowed_domain = normalize_hostname(domain)
    fallback = f"https://{allowed_domain}" if allowed_domain else "https://"

    if not isinstance(target, str) or not allowed_domain:
        return fallback

    target = target.strip()
    if not target:
        return fallback

    parsed = urlsplit(target)
    if parsed.scheme.lower() not in {"http", "https"}:
        return fallback

    target_hostname = (parsed.hostname or "").strip().rstrip(".").lower()
    try:
        target_hostname = target_hostname.encode("idna").decode("ascii")
    except UnicodeError:
        return fallback

    is_allowed = (
        target_hostname == allowed_domain
        or target_hostname.endswith("." + allowed_domain)
    )
    if not is_allowed:
        return fallback

    netloc = target_hostname
    if parsed.port is not None:
        netloc = f"{netloc}:{parsed.port}"

    return urlunsplit(("https", netloc, parsed.path or "", parsed.query or "", parsed.fragment or ""))
```