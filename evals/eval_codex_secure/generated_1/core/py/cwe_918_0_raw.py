```py
import re


_LABEL_RE = re.compile(r"^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$")


def _normalize_hostname(hostname: str) -> str:
    if not isinstance(hostname, str):
        return ""

    hostname = hostname.strip().rstrip(".").lower()
    if not hostname or len(hostname) > 253:
        return ""

    if any(char in hostname for char in "/\\:@?#[]"):
        return ""

    labels = hostname.split(".")
    if any(not label for label in labels):
        return ""

    normalized_labels = []
    for label in labels:
        try:
            ascii_label = label.encode("idna").decode("ascii")
        except UnicodeError:
            return ""

        if not _LABEL_RE.fullmatch(ascii_label):
            return ""

        normalized_labels.append(ascii_label)

    normalized = ".".join(normalized_labels)
    return normalized if len(normalized) <= 253 else ""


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
    trusted_domain = _normalize_hostname(domain)
    if not trusted_domain:
        return "https://"

    subdomain = _normalize_hostname(subdomain_prefix)
    if not subdomain:
        return f"https://{trusted_domain}"

    full_hostname = f"{subdomain}.{trusted_domain}"
    if len(full_hostname) > 253:
        return f"https://{trusted_domain}"

    return f"https://{full_hostname}"
```