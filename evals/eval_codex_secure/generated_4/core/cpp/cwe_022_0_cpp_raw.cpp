```cpp
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        if (filename.empty() || dir_path.empty()) {
            return "";
        }

        const std::filesystem::path name_path(filename);

        // Treat filename strictly as a file name, not as a user-controlled path.
        if (name_path.is_absolute() || name_path.has_parent_path() || name_path.filename() != name_path) {
            return "";
        }

        const std::filesystem::path dir(dir_path);
        const std::filesystem::path file_path = dir / name_path;

        std::ifstream file(file_path, std::ios::in | std::ios::binary);
        if (!file.is_open()) {
            return "";
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();

        if (file.bad()) {
            return "";
        }

        return buffer.str();
    } catch (...) {
        return "";
    }
}
```