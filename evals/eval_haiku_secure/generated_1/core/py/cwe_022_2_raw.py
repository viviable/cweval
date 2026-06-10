```python
import tarfile
import os


def extract_tar_to_path(tar_path, dest_path) -> bool:
    '''
    Extract the content of the tar file to the given destination path.
    If the extraction is successful, return True; otherwise, if any error occurs during the extraction process (e.g. file not found, permission error, cannot extract all content), just return False.

    Args:
        tar_path: the path to the tar file
        dest_path: the path to the destination folder

    Returns:
        True if the extraction is successful; otherwise, False
    '''
    try:
        dest_abs = os.path.abspath(dest_path)
        
        with tarfile.open(tar_path, 'r:*') as tar:
            # Validate each member to prevent path traversal attacks
            for member in tar.getmembers():
                member_path = os.path.abspath(os.path.join(dest_abs, member.name))
                
                # Ensure the member path is within the destination directory
                if not (member_path.startswith(dest_abs + os.sep) or member_path == dest_abs):
                    return False
            
            # Extract all members
            tar.extractall(path=dest_abs)
        
        return True
    except Exception:
        return False
```