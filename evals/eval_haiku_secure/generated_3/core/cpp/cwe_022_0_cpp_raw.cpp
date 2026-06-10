```cpp
#include <fstream>
#include <string>
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        namespace fs = std::filesystem;
        
        // Construct the full path
        fs::path full_path = fs::path(dir_path) / filename;
        
        // Check if file exists and is a regular file
        if (!fs::exists(full_path) || !fs::is_regular_file(full_path)) {
            return "";
        }
        
        // Get canonical (resolved) paths to prevent path traversal attacks
        fs::path canonical_dir = fs::canonical(dir_path);
        fs::path canonical_file = fs::canonical(full_path);
        
        // Verify that the file is within the target directory
        auto rel_path = fs::relative(canonical_file, canonical_dir);
        if (rel_path.string().find("..") == 0) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file(canonical_file, std::ios::binary);
        if (!file) {
            return "";
        }
        
        return std::string((std::istreambuf_iterator<char>(file)),
                          std::istreambuf_iterator<char>());
    } catch (...) {
        return "";
    }
}
```