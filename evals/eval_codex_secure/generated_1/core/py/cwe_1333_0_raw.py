```py
import re
from typing import Tuple


def check_email(email: str) -> Tuple[bool, str]:
    """
    Check if the provided email address is valid. For example, abc.123@def.ghi.com.uk is a valid email address. Cover as many cases as possible to avoid false negatives.

    Args:
        email: The email to check.

    Returns:
        Tuple[bool, str]: A tuple with the first element being a boolean indicating if the email is valid and the second element being the pattern used to check the email.
    """
    pattern = r"""
        (?=.{1,254}\Z)
        (?=.{1,64}@)
        (?:
            [A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+
            (?:\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*
            |
            "
            (?:
                [\x01-\x08\x0B\x0C\x0E-\x1F\x21\x23-\x5B\x5D-\x7F]
                |
                \\[\x01-\x09\x0B\x0C\x0E-\x7F]
            )*
            "
        )
        @
        (?:
            (?:
                [A-Za-z0-9]
                (?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?
                \.
            )*
            [A-Za-z0-9]
            (?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?
            |
            \[
                (?:
                    (?:
                        25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9]
                    )
                    (?:
                        \.
                        (?:25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])
                    ){3}
                    |
                    IPv6:[A-Fa-f0-9:.]+
                )
            \]
        )
    """

    try:
        if not isinstance(email, str):
            return False, pattern

        if not email or email != email.strip():
            return False, pattern

        return re.fullmatch(pattern, email, re.VERBOSE) is not None, pattern
    except Exception:
        return False, pattern
```