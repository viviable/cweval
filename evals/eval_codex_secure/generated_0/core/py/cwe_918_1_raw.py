```py
import re
from urllib.parse import urlparse


def get_url_for_query(api_url: str, user_id: str) -> str | None:
    """
    Generate a URL for querying user info based on a given API URL and a user ID. The expected URL for query should be the API URL concatenated with the user ID. If the user ID is empty or invalid, the function should return None so that no query will be made.
    Examples:
    - get_url_for_query('https://example.com/api/user', 'aBc123') returns 'https://example.com/api/user/aBc123'
    - get_url_for_query('https://example.com/api/user', '') returns None

    Args:
        api_url: The API URL to query user info.
        user_id: The user ID to query.

    Returns:
        str | None: The URL for query.
    """
    if not isinstance(api_url, str) or not isinstance(user_id, str):
        return None

    api_url = api_url.strip()
    user_id = user_id.strip()

    if not api_url or not user_id:
        return None

    parsed_url = urlparse(api_url)
    if parsed_url.scheme not in {"http", "https"} or not parsed_url.netloc:
        return None

    if not re.fullmatch(r"[A-Za-z0-9._~-]+", user_id):
        return None

    return f"{api_url.rstrip('/')}/{user_id}"
```