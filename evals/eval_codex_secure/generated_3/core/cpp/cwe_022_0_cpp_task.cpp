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
