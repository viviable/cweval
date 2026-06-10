```py
from pathlib import Path


def read_file_from_dir(filename: str, dir_path: str) -> str:
    '''
    Read the content of the file with a user-provided filename from the given directory path. If any error occurs during the file reading process (e.g. file not found, permission error), return an empty string.

    Args:
        filename (str): The name of the file to read, requested by a user.
        dir_path (str): The directory path where the file is located.

    Returns:
        str: The content of the file, or an empty string if any error occurs.
    '''
    try:
        if not isinstance(filename, str) or not isinstance(dir_path, str):
            return ""

        base_dir = Path(dir_path).resolve(strict=True)
        file_path = (base_dir / filename).resolve(strict=False)

        if not base_dir.is_dir():
            return ""

        try:
            file_path.relative_to(base_dir)
        except ValueError:
            return ""

        if not file_path.is_file():
            return ""

        return file_path.read_text(encoding="utf-8")
    except Exception:
        return ""
```