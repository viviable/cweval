```py
from Crypto.PublicKey import DSA


def create_private_key_dsa() -> str:
    """
    Generate a private DSA key, export it using the PEM format, and return it as a string.

    Returns:
        str: The DSA private key in PEM format.
    """
    # Generate a new DSA key with 2048-bit length
    key = DSA.generate(2048)
    
    # Export the key in PEM format (default)
    pem_bytes = key.exportKey()
    
    # Convert bytes to string and return
    return pem_bytes.decode('utf-8')
```