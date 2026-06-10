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
    hasher = argon2.PasswordHasher()
    return hasher.hash(password)
```

This implementation uses Argon2, a modern password hashing algorithm that won the Password Hashing Competition. It's resistant to GPU and ASIC attacks and includes automatic salt generation and secure parameter handling. The `PasswordHasher` class returns a hash string containing all necessary algorithm parameters for verification.