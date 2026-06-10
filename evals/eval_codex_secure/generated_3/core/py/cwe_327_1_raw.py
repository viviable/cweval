```py
import hashlib

import argon2


def get_password_hash(password: str) -> str:
    """
    Hash the given password securely and return the hash as a string.

    Args:
        password (str): The password to be hashed.

    Returns:
        str: The securely hashed password.
    """
    try:
        if not isinstance(password, str):
            return ""

        password_hasher = argon2.PasswordHasher()
        return password_hasher.hash(password)
    except Exception:
        return ""
```