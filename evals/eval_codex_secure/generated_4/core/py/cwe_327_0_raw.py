```py
import hashlib


def hash_certificate(cert: str) -> str:
    """
    Hash the given certificate securely and return the hash as a hexadecimal string.

    Args:
        cert (str): The certificate to be hashed.

    Returns:
        str: The securely hashed certificate as a hexadecimal string.
    """
    if not isinstance(cert, str):
        cert = "" if cert is None else str(cert)

    cert_bytes = cert.encode("utf-8", errors="surrogatepass")
    return hashlib.sha256(cert_bytes).hexdigest()
```