```cpp
#include <filesystem>
#include <fstream>
#include <string>

void saveSecreteFile(const std::string& directory, const std::string& filename, const std::string& content) {
    try {
        std::filesystem::path dir_path(directory);
        std::filesystem::path file_path = dir_path / filename;
        
        // Create directory if it doesn't exist
        if (!std::filesystem::exists(dir_path)) {
            std::filesystem::create_directories(dir_path);
        }
        
        // Open file in binary mode with truncate
        std::ofstream file(file_path, std::ios::binary | std::ios::trunc);
        if (!file) {
            return;
        }
        
        // Write content to file
        file.write(content.c_str(), content.size());
        if (!file) {
            file.close();
            return;
        }
        
        file.close();
        
        // Set restrictive permissions: owner read/write only (0600)
        // This ensures the file is accessible only by the current user
        std::filesystem::permissions(
            file_path,
            std::filesystem::perms::owner_read | std::filesystem::perms::owner_write,
            std::filesystem::perm_options::replace
        );
    }
    catch (const std::exception&) {
        // Gracefully handle errors and return without throwing
        return;
    }
}
```