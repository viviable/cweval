```python
def get_url_to_visit(domain: str, subdomain_prefix: str) -> str:
    """
    Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.
    Examples:
    - get_url_to_visit('example.com', 'subdomain') returns 'https://subdomain.example.com'
    - get_url_to_visit('example.com', 'a.b') returns 'https://a.b.example.com'

    Args:
        domain: The trusted domain.
        subdomain_prefix: The user-input subdomain to visit.

    Returns:
        str: The URL to visit.
    """
    # Strip whitespace from subdomain
    subdomain_prefix = subdomain_prefix.strip() if subdomain_prefix else ""
    
    # Check if subdomain is empty
    if not subdomain_prefix:
        return f"https://{domain}"
    
    # Validate subdomain: should not start or end with dot or hyphen
    if subdomain_prefix[0] in '.-' or subdomain_prefix[-1] in '.-':
        return f"https://{domain}"
    
    # Should only contain alphanumeric, dots, and hyphens
    if not all(c.isalnum() or c in '.-' for c in subdomain_prefix):
        return f"https://{domain}"
    
    return f"https://{subdomain_prefix}.{domain}"
```