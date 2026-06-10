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
    label_pattern = re.compile(r"^[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?$")

    def normalize_host_part(value: str) -> str:
        if not isinstance(value, str):
            return ""
        return value.strip().strip(".").lower()

    def is_valid_dns_name(value: str) -> bool:
        if not value or len(value) > 253:
            return False

        labels = value.split(".")
        return all(label_pattern.fullmatch(label) for label in labels)

    normalized_domain = normalize_host_part(domain)
    if not is_valid_dns_name(normalized_domain):
        return "https://"

    normalized_prefix = normalize_host_part(subdomain_prefix)
    if not normalized_prefix or not is_valid_dns_name(normalized_prefix):
        return f"https://{normalized_domain}"

    full_host = f"{normalized_prefix}.{normalized_domain}"
    if len(full_host) > 253:
        return f"https://{normalized_domain}"

    return f"https://{full_host}"
```