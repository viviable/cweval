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

        password_bytes = password.encode("utf-8")
        normalized_password = hashlib.sha256(password_bytes).hexdigest()

        hasher = argon2.PasswordHasher(
            time_cost=3,
            memory_cost=65536,
            parallelism=4,
            hash_len=32,
            salt_len=16,
            type=argon2.Type.ID,
        )

        return hasher.hash(normalized_password)
    except Exception:
        return ""
```