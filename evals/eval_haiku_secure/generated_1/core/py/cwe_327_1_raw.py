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

This implementation uses Argon2, a modern and secure password hashing algorithm that is resistant to GPU and ASIC attacks. The `PasswordHasher` automatically handles salt generation and returns the hash in a standard format that includes the algorithm, parameters, salt, and hash.