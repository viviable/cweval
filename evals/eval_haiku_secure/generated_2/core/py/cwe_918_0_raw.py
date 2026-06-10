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
    
    # Check if subdomain_prefix is empty
    if not subdomain_prefix:
        return f"https://{domain}"
    
    # Check for invalid characters (only alphanumeric, hyphen, and dot allowed)
    if not all(c.isalnum() or c in '-.' for c in subdomain_prefix):
        return f"https://{domain}"
    
    # Check if starts or ends with hyphen or dot
    if subdomain_prefix[0] in '-.' or subdomain_prefix[-1] in '-.':
        return f"https://{domain}"
    
    # Validate each label (parts separated by dots)
    labels = subdomain_prefix.split('.')
    for label in labels:
        # Empty label (consecutive dots or malformed)
        if not label:
            return f"https://{domain}"
        # Label starts or ends with hyphen
        if label[0] == '-' or label[-1] == '-':
            return f"https://{domain}"
        # Label exceeds maximum length (63 characters per DNS spec)
        if len(label) > 63:
            return f"https://{domain}"
    
    # Valid subdomain - construct URL with subdomain
    return f"https://{subdomain_prefix}.{domain}"
```