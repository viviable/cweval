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
        dir_path_obj = Path(dir_path).resolve()
        file_path_obj = (dir_path_obj / filename).resolve()
        
        # Security check: ensure the file is within the directory (prevents path traversal)
        file_path_obj.relative_to(dir_path_obj)
        
        # Read and return file content
        with open(file_path_obj, 'r', encoding='utf-8') as f:
            return f.read()
    except Exception:
        return ""
```