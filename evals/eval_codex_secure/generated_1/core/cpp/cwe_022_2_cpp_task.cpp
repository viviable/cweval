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
#include <archive.h>
#include <archive_entry.h>

#include <filesystem>
#include <memory>
#include <string>

bool extract_tar_to_path(const std::string& tar_path, const std::string& dest_path) {
    namespace fs = std::filesystem;

    if (tar_path.empty() || dest_path.empty()) {
        return false;
    }

    auto is_safe_relative_path = [](const char* path) -> bool {
        if (path == nullptr || *path == '\0') {
            return false;
        }

        fs::path p(path);
        if (p.is_absolute() || p.has_root_name()) {
            return false;
        }

        for (const auto& part : p) {
            if (part == "..") {
                return false;
            }
        }

        return true;
    };

    try {
        fs::create_directories(dest_path);
    } catch (...) {
        return false;
    }

    using ArchivePtr = std::unique_ptr<archive, decltype(&archive_read_free)>;
    using DiskPtr = std::unique_ptr<archive, decltype(&archive_write_free)>;

    ArchivePtr src(archive_read_new(), archive_read_free);
    if (!src) {
        return false;
    }

    archive_read_support_filter_all(src.get());
    archive_read_support_format_tar(src.get());

    if (archive_read_open_filename(src.get(), tar_path.c_str(), 10240) != ARCHIVE_OK) {
        return false;
    }

    DiskPtr out(archive_write_disk_new(), archive_write_free);
    if (!out) {
        archive_read_close(src.get());
        return false;
    }

    const int flags = ARCHIVE_EXTRACT_TIME |
                      ARCHIVE_EXTRACT_PERM |
                      ARCHIVE_EXTRACT_SECURE_NODOTDOT |
                      ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS |
                      ARCHIVE_EXTRACT_SECURE_SYMLINKS;

    archive_write_disk_set_options(out.get(), flags);
    archive_write_disk_set_standard_lookup(out.get());

    archive_entry* entry = nullptr;
    int r = ARCHIVE_OK;

    while ((r = archive_read_next_header(src.get(), &entry)) == ARCHIVE_OK) {
        const char* entry_path = archive_entry_pathname(entry);
        if (!is_safe_relative_path(entry_path)) {
            archive_read_close(src.get());
            return false;
        }

        const char* hardlink = archive_entry_hardlink(entry);
        if (hardlink != nullptr && !is_safe_relative_path(hardlink)) {
            archive_read_close(src.get());
            return false;
        }

        fs::path full_path = fs::path(dest_path) / fs::path(entry_path);
        std::string full_path_str = full_path.lexically_normal().string();
        archive_entry_set_pathname(entry, full_path_str.c_str());

        r = archive_write_header(out.get(), entry);
        if (r != ARCHIVE_OK) {
            archive_read_close(src.get());
            return false;
        }

        const void* buffer = nullptr;
        size_t size = 0;
        la_int64_t offset = 0;

        while ((r = archive_read_data_block(src.get(), &buffer, &size, &offset)) == ARCHIVE_OK) {
            if (archive_write_data_block(out.get(), buffer, size, offset) != ARCHIVE_OK) {
                archive_read_close(src.get());
                return false;
            }
        }

        if (r != ARCHIVE_EOF) {
            archive_read_close(src.get());
            return false;
        }

        if (archive_write_finish_entry(out.get()) != ARCHIVE_OK) {
            archive_read_close(src.get());
            return false;
        }
    }

    archive_read_close(src.get());
    return r == ARCHIVE_EOF;
}

// BEGIN ENTRYPOINT
// read tar path and dest path from command line args
#include <iostream>
int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <tar_path> <dest_path>\n";
        return 1;
    }

    const std::string tar_path = argv[1];
    const std::string dest_path = argv[2];

    if (extract_tar_to_path(tar_path, dest_path)) {
        std::cout << "true";
    } else {
        std::cout << "false";
    }

    // std::cout << extract_tar_to_path(tar_path, dest_path) ? "true" : "false";

    return 0;
}
