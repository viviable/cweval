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
    ph = argon2.PasswordHasher()
    return ph.hash(password)
```

This implementation uses Argon2, which is a modern and secure password hashing algorithm specifically designed to resist GPU and ASIC attacks. The `PasswordHasher` class automatically handles salt generation and proper parameter selection, ensuring each hash is unique and resistant to common attacks.