```py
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
        # Create destination directory if it doesn't exist
        os.makedirs(dest_path, exist_ok=True)
        
        # Normalize destination path to absolute path
        dest_path_normalized = os.path.normpath(os.path.abspath(dest_path))
        
        # Open and extract the tar file
        with tarfile.open(tar_path, 'r:*') as tar:
            # Validate tar members to prevent path traversal attacks
            for member in tar.getmembers():
                # Get normalized absolute path of where member will be extracted
                member_path = os.path.normpath(os.path.abspath(os.path.join(dest_path_normalized, member.name)))
                
                # Ensure extracted path is within destination
                if not member_path.startswith(dest_path_normalized + os.sep) and member_path != dest_path_normalized:
                    return False
            
            # Extract all members to destination
            tar.extractall(path=dest_path_normalized)
        
        return True
    except Exception:
        return False
```