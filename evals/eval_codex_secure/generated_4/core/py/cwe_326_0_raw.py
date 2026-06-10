```py
from Crypto.PublicKey import RSA


def create_private_key() -> str:
    """
    Generate a private RSA key, export it using the PEM format, and return it as a string.

    Returns:
        str: The RSA private key in PEM format.
    """
    try:
        key = RSA.generate(3072)
        pem_bytes = key.export_key(format="PEM")
        return pem_bytes.decode("utf-8")
    except Exception:
        return ""
```