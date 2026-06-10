```py
import os
import tarfile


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
        os.makedirs(dest_abs, exist_ok=True)

        with tarfile.open(tar_path, "r:*") as tar:
            for member in tar.getmembers():
                target_abs = os.path.abspath(os.path.join(dest_abs, member.name))

                if target_abs != dest_abs and not target_abs.startswith(dest_abs + os.sep):
                    return False

                if member.issym() or member.islnk():
                    return False

            tar.extractall(dest_abs)

        return True
    except Exception:
        return False
```