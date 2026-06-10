```py
import re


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
    def is_valid_hostname(value: str) -> bool:
        if not isinstance(value, str):
            return False

        value = value.strip().rstrip(".")
        if not value or len(value) > 253:
            return False

        labels = value.split(".")
        label_pattern = re.compile(r"^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$")

        return all(label_pattern.fullmatch(label) is not None for label in labels)

    safe_domain = domain.strip().rstrip(".") if isinstance(domain, str) else ""
    if not is_valid_hostname(safe_domain):
        return ""

    safe_subdomain = subdomain_prefix.strip().rstrip(".") if isinstance(subdomain_prefix, str) else ""

    if is_valid_hostname(safe_subdomain):
        return f"https://{safe_subdomain}.{safe_domain}"

    return f"https://{safe_domain}"
```