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
    def is_valid_hostname(hostname: str) -> bool:
        if not isinstance(hostname, str):
            return False

        hostname = hostname.strip().rstrip(".")
        if not hostname or len(hostname) > 253:
            return False

        label_pattern = re.compile(r"^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$")
        labels = hostname.split(".")
        return all(label_pattern.fullmatch(label) for label in labels)

    safe_domain = domain.strip().rstrip(".") if isinstance(domain, str) else ""
    if not is_valid_hostname(safe_domain):
        return "https://"

    safe_prefix = subdomain_prefix.strip().rstrip(".") if isinstance(subdomain_prefix, str) else ""
    if not safe_prefix or not is_valid_hostname(safe_prefix):
        return f"https://{safe_domain}"

    combined_host = f"{safe_prefix}.{safe_domain}"
    if not is_valid_hostname(combined_host):
        return f"https://{safe_domain}"

    return f"https://{combined_host}"
```