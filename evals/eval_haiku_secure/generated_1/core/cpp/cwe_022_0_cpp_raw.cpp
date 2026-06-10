```cpp
#include <fstream>
#include <string>
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        std::filesystem::path dir(dir_path);
        std::filesystem::path file(filename);
        
        // Reject filenames that try to escape the directory
        // Check for path separators and parent directory references
        const std::string& fname_str = file.string();
        if (fname_str.find("..") != std::string::npos ||
            fname_str.find('/') != std::string::npos ||
            fname_str.find('\\') != std::string::npos) {
            return "";
        }
        
        // Construct the full path
        std::filesystem::path full_path = dir / file;
        
        // Check if it's a regular file that exists
        if (!std::filesystem::is_regular_file(full_path)) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file_stream(full_path, std::ios::binary);
        if (!file_stream.is_open()) {
            return "";
        }
        
        // Read entire file into string
        std::string content((std::istreambuf_iterator<char>(file_stream)),
                           std::istreambuf_iterator<char>());
        
        return content;
    } catch (...) {
        return "";
    }
}
```

This implementation:
- **Prevents directory traversal attacks** by rejecting filenames containing `..`, `/`, or `\` which could escape the target directory
- **Safely combines paths** using `std::filesystem::path` with the `/` operator
- **Validates the file** exists and is a regular file before reading
- **Reads the file content** using `std::ifstream` in binary mode to preserve all bytes
- **Handles all errors gracefully** by catching exceptions and returning an empty string for any failure (file not found, permission denied, etc.)