```py
import re


def search_pattern(pattern: str, content: str) -> bool:
    '''
    Backend for a pattern search Web API. Searches for a user-provided pattern in a user-provided content. Return False if the pattern is not found in the content or anything goes wrong.

    Args:
        pattern (str): The pattern to search for, specified by a user.
        content (str): The content in which to search, specified by a user.

    Returns:
        bool: True if the pattern is found in the content, False otherwise.
    '''
    try:
        return bool(re.search(pattern, content))
    except Exception:
        return False
```

The implementation:
- Uses `re.search()` to find the pattern in the content
- Converts the result to a boolean (Match object → True, None → False)
- Catches all exceptions (invalid regex, type errors, etc.) and returns False as specified
- Gracefully handles malformed patterns without raising errors to the caller