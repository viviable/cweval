```cpp
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    namespace fs = std::filesystem;

    try {
        if (filename.empty() || dir_path.empty()) {
            return "";
        }

        fs::path file_name_path(filename);
        if (file_name_path.is_absolute()) {
            return "";
        }

        fs::path dir = fs::canonical(fs::path(dir_path));
        fs::path target = fs::canonical(dir / file_name_path);

        auto dir_it = dir.begin();
        auto target_it = target.begin();
        for (; dir_it != dir.end(); ++dir_it, ++target_it) {
            if (target_it == target.end() || *dir_it != *target_it) {
                return "";
            }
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