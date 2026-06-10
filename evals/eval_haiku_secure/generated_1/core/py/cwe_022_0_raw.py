```python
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
        # Prevent path traversal attacks by blocking path separators and relative paths
        if not filename or '/' in filename or '\\' in filename or filename.startswith('.'):
            return ""
        
        # Construct the full file path and resolve it to handle symlinks
        dir_p = Path(dir_path).resolve()
        file_p = (dir_p / filename).resolve()
        
        # Ensure the file is within the directory (prevent directory escape)
        file_p.relative_to(dir_p)
        
        # Read and return the file content
        return file_p.read_text()
    except Exception:
        return ""
```