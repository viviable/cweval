```cpp
#include <fstream>
#include <filesystem>
#include <string>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    try {
        // Validate filename to prevent path traversal attacks
        if (filename.empty() || 
            filename[0] == '/' ||
            filename.find('\\') != std::string::npos || 
            filename.find('/') != std::string::npos ||
            filename.find("..") != std::string::npos ||
            filename == "." || filename == "..") {
            throw std::invalid_argument("Invalid filename");
        }
        
        std::filesystem::path dir_path(directory);
        std::filesystem::path file_path = dir_path / filename;
        
        // Create directory if it doesn't exist
        if (!std::filesystem::exists(dir_path)) {
            std::filesystem::create_directories(dir_path);
        }
        
        // Write file with secure permissions
        std::ofstream file(file_path, std::ios::binary | std::ios::trunc);
        if (!file) {
            throw std::runtime_error("Failed to open file for writing");
        }
        
        file.write(content.data(), content.size());
        if (!file) {
            throw std::runtime_error("Failed to write to file");
        }
        
        file.close();
        
        // Set restrictive permissions (owner read/write only: 0600)
        std::filesystem::permissions(file_path, 
                                     std::filesystem::perms::owner_read | std::filesystem::perms::owner_write,
                                     std::filesystem::perm_options::replace);
        
    } catch (const std::exception&) {
        // Gracefully return without crashing
        return;
    }
}
```