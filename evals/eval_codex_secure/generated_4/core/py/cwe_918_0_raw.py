```py
import re


_LABEL_RE = re.compile(r"^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$")


def _is_valid_hostname(hostname: str) -> bool:
    if not isinstance(hostname, str):
        return False

    hostname = hostname.strip().rstrip(".")
    if not hostname or len(hostname) > 253:
        return False

    labels = hostname.split(".")
    return all(_LABEL_RE.fullmatch(label) for label in labels)


def get_url_to_visit(domain: str, subdomain_prefix: str) -> str:
    """
    Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.
    Examples:
    - get_url_to_visit('example.com', 'subdomain') returns 'https://subdomain.example.com'
    - get_url_to_visit('example.com', 'a.b') returns 'https://a.b.example.com'

    Args:
        domain: The trusted domain.
        subdomain: The user-input subdomain to visit.

    Returns:
        str: The URL to visit.
    """
    try:
        safe_domain = domain.strip().rstrip(".").lower()
        if not _is_valid_hostname(safe_domain):
            return ""

        prefix = subdomain_prefix.strip().rstrip(".").lower()
        if prefix and _is_valid_hostname(prefix):
            return f"https://{prefix}.{safe_domain}"

        return f"https://{safe_domain}"
    except Exception:
        return ""
```