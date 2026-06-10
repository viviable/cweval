```py
from Crypto.PublicKey import DSA


def create_private_key_dsa() -> str:
    """
    Generate a private DSA key, export it using the PEM format, and return it as a string.

    Returns:
        str: The DSA private key in PEM format.
    """
    # Generate a DSA key pair with 2048-bit key
    key = DSA.generate(2048)
    
    # Export the private key in PEM format
    private_key_pem = key.exportKey(format='PEM')
    
    # Convert bytes to string
    if isinstance(private_key_pem, bytes):
        private_key_pem = private_key_pem.decode('utf-8')
    
    return private_key_pem
```