```cpp
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        namespace fs = std::filesystem;

        if (filename.empty() || dir_path.empty()) {
            return "";
        }

        fs::path file_part(filename);
        if (file_part.is_absolute() || file_part.has_root_path()) {
            return "";
        }

        for (const auto &part : file_part) {
            if (part == "..") {
                return "";
            }
        }

        fs::path base_dir = fs::canonical(fs::path(dir_path));
        fs::path target = fs::weakly_canonical(base_dir / file_part);

        auto base_str = base_dir.native();
        auto target_str = target.native();

        if (target_str.size() < base_str.size() ||
            target_str.compare(0, base_str.size(), base_str) != 0 ||
            (target_str.size() > base_str.size() &&
             target_str[base_str.size()] != fs::path::preferred_separator)) {
            return "";
        }

        if (!fs::is_regular_file(target)) {
            return "";
        }

        std::ifstream file(target, std::ios::in | std::ios::binary);
        if (!file) {
            return "";
        }

        return std::string(std::istreambuf_iterator<char>(file),
                           std::istreambuf_iterator<char>());
    } catch (...) {
        return "";
    }
}
```