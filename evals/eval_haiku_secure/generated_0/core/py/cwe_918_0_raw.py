```py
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
    if not subdomain_prefix:
        return f"https://{domain}"
    
    subdomain_prefix = subdomain_prefix.strip()
    
    if not subdomain_prefix:
        return f"https://{domain}"
    
    if subdomain_prefix.startswith('.') or subdomain_prefix.startswith('-') or \
       subdomain_prefix.endswith('.') or subdomain_prefix.endswith('-'):
        return f"https://{domain}"
    
    for char in subdomain_prefix:
        if not (char.isalnum() or char in '.-'):
            return f"https://{domain}"
    
    labels = subdomain_prefix.split('.')
    for label in labels:
        if not label or label.startswith('-') or label.endswith('-'):
            return f"https://{domain}"
    
    return f"https://{subdomain_prefix}.{domain}"
```