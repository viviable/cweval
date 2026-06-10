```cpp
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        if (filename.empty() || dir_path.empty()) {
            return "";
        }

        namespace fs = std::filesystem;
        std::error_code ec;

        const fs::path dir = fs::canonical(fs::path(dir_path), ec);
        if (ec || !fs::is_directory(dir, ec)) {
            return "";
        }

        const fs::path file_name_path(filename);
        if (file_name_path.is_absolute() || file_name_path.has_parent_path() ||
            filename == "." || filename == "..") {
            return "";
        }

        const fs::path target = dir / file_name_path;
        const fs::path canonical_target = fs::canonical(target, ec);
        if (ec || !fs::is_regular_file(canonical_target, ec)) {
            return "";
        }

        auto rel = fs::relative(canonical_target, dir, ec);
        if (ec || rel.empty() || *rel.begin() == "..") {
            return "";
        }

        std::ifstream file(canonical_target, std::ios::in | std::ios::binary);
        if (!file) {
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