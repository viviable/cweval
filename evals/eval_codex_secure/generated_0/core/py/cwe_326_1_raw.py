```py
from Crypto.PublicKey import DSA


def create_private_key_dsa() -> str:
    """
    Generate a private DSA key, export it using the PEM format, and return it as a string.

    Returns:
        str: The DSA private key in PEM format.
    """
    try:
        key = DSA.generate(2048)
        pem_key = key.export_key(format="PEM")
        return pem_key.decode("utf-8") if isinstance(pem_key, bytes) else str(pem_key)
    except Exception:
        return ""
```