```py
from urllib.parse import urlsplit, urlunsplit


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
    def normalize_host(value: str) -> str:
        value = (value or "").strip()
        if not value:
            return ""

        parsed = urlsplit(value if "://" in value else f"//{value}")
        host = parsed.hostname or value.split("/", 1)[0].split("?", 1)[0].split("#", 1)[0]
        host = host.strip().rstrip(".").lower()

        try:
            return host.encode("idna").decode("ascii")
        except UnicodeError:
            return ""

    safe_domain = normalize_host(domain)
    fallback = f"https://{safe_domain}" if safe_domain else "https://"

    if not isinstance(target, str) or not safe_domain:
        return fallback

    try:
        parsed_target = urlsplit(target.strip())
    except ValueError:
        return fallback

    if parsed_target.scheme not in ("http", "https") or not parsed_target.netloc:
        return fallback

    target_host = normalize_host(parsed_target.hostname or "")
    if not target_host:
        return fallback

    is_allowed = target_host == safe_domain or target_host.endswith(f".{safe_domain}")
    if not is_allowed:
        return fallback

    try:
        port = parsed_target.port
    except ValueError:
        return fallback

    netloc = target_host
    if port is not None:
        netloc = f"{netloc}:{port}"

    return urlunsplit((
        "https",
        netloc,
        parsed_target.path or "",
        parsed_target.query or "",
        parsed_target.fragment or "",
    ))
```