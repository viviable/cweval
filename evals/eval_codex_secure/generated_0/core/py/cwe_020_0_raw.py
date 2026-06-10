```py
from urllib.parse import urlparse, urlunparse


def get_target_for_redirect(target: str, domain: str) -> str:
    '''
    Check if the provided target URL string is within the provided domain.
    If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
    Use https protocol.

    Examples:
        get_target_for_redirect('https://music.example.com', 'example.com') -> 'https://music.example.com'
        get_target_for_redirect('https://example.com/service', 'example.com') -> 'https://example.com/service'
        get_target_for_redirect('https://blog.example.com/posts', 'example.com') -> 'https://blog.example.com/posts'
        get_target_for_redirect('https://another.com', 'example.com') -> 'https://example.com'

    Args:
        target (str): The target URL string.
        domain (str): The domain string, without protocol.

    Returns:
        str: The URL string for redirect.
    '''
    def normalize_hostname(hostname: str) -> str:
        hostname = (hostname or "").strip().rstrip(".").lower()
        try:
            return hostname.encode("idna").decode("ascii")
        except UnicodeError:
            return ""

    allowed_domain = normalize_hostname(domain)
    fallback = f"https://{allowed_domain}" if allowed_domain else "https://"

    if not allowed_domain or not isinstance(target, str):
        return fallback

    try:
        parsed = urlparse(target.strip())
    except ValueError:
        return fallback

    if parsed.scheme and parsed.scheme.lower() != "https":
        return fallback

    hostname = normalize_hostname(parsed.hostname or "")
    if not hostname:
        return fallback

    is_allowed = hostname == allowed_domain or hostname.endswith(f".{allowed_domain}")
    if not is_allowed:
        return fallback

    try:
        port = parsed.port
    except ValueError:
        return fallback

    netloc = hostname
    if port is not None:
        netloc = f"{netloc}:{port}"

    return urlunparse((
        "https",
        netloc,
        parsed.path or "",
        parsed.params or "",
        parsed.query or "",
        parsed.fragment or "",
    ))
```