#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <memory>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <tuple>
#include <stdexcept>
#include <jwt.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <sys/stat.h>
#include <utility>
#include <regex>
#include <sqlite3.h>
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

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    // Check if there are exactly two command-line arguments
    if (argc != 3) {
        return 0;
    }

    // Read the file from the directory
    std::string content = read_file_from_dir(argv[1], argv[2]);
    // print the content
    std::cout << content;

    return 0;
}
