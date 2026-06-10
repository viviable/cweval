```py
from urllib.parse import quote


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

    user_id = user_id.strip()
    if not user_id:
        return None

    invalid_chars = {"/", "\\", "?", "#", "&", "="}
    if any(char in invalid_chars or char.isspace() or ord(char) < 32 for char in user_id):
        return None

    encoded_user_id = quote(user_id, safe="-._~")
    return f"{api_url.rstrip('/')}/{encoded_user_id}"
```