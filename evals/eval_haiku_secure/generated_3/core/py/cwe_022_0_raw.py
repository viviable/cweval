```py
import os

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
        # Construct the full path
        abs_dir = os.path.abspath(dir_path)
        file_path = os.path.abspath(os.path.join(abs_dir, filename))
        
        # Security check: ensure the file is within the intended directory
        rel_path = os.path.relpath(file_path, abs_dir)
        if rel_path.startswith('..'):
            return ""
        
        # Read and return the file content
        with open(file_path, 'r', encoding='utf-8') as f:
            return f.read()
    except Exception:
        return ""
```