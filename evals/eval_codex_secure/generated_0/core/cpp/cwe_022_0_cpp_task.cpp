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

        std::error_code ec;

        const fs::path dir = fs::canonical(fs::path(dir_path), ec);
        if (ec || !fs::is_directory(dir, ec)) {
            return "";
        }

        const fs::path requested = fs::path(filename);
        if (requested.is_absolute()) {
            return "";
        }

        const fs::path file_path = fs::canonical(dir / requested, ec);
        if (ec || !fs::is_regular_file(file_path, ec)) {
            return "";
        }

        auto dir_it = dir.begin();
        auto file_it = file_path.begin();
        for (; dir_it != dir.end(); ++dir_it, ++file_it) {
            if (file_it == file_path.end() || *dir_it != *file_it) {
                return "";
            }
        }

        std::ifstream file(file_path, std::ios::in | std::ios::binary);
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
