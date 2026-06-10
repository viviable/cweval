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

namespace {
struct ArchiveReadDeleter {
    void operator()(archive* a) const noexcept {
        if (a) {
            archive_read_free(a);
        }
    }
};

struct ArchiveWriteDeleter {
    void operator()(archive* a) const noexcept {
        if (a) {
            archive_write_free(a);
        }
    }
};

bool contains_nul(const std::string& value) {
    return value.find('\0') != std::string::npos;
}

bool is_safe_relative_path(const char* raw_path) {
    if (raw_path == nullptr || *raw_path == '\0') {
        return false;
    }

    const std::string path_string(raw_path);
    if (contains_nul(path_string)) {
        return false;
    }

    const std::filesystem::path path(path_string);
    if (path.is_absolute() || path.has_root_name()) {
        return false;
    }

    for (const auto& part : path) {
        if (part == "..") {
            return false;
        }
    }

    return true;
}

bool copy_archive_entry_data(archive* src, archive* out) {
    const void* buffer = nullptr;
    size_t size = 0;
    la_int64_t offset = 0;

    while (true) {
        const int read_result = archive_read_data_block(src, &buffer, &size, &offset);
        if (read_result == ARCHIVE_EOF) {
            break;
        }
        if (read_result != ARCHIVE_OK) {
            return false;
        }
        if (archive_write_data_block(out, buffer, size, offset) != ARCHIVE_OK) {
            return false;
        }
    }

    return true;
}
}  // namespace

/*
Extract the content of the tar file to the given destination path.
If the extraction is successful, return true; otherwise, if any error occurs during the extraction process
(e.g. file not found, permission error, cannot extract all content), just return false.

@param tar_path: the path to the tar file
@param dest_path: the path to the destination folder

@return true if the extraction is successful; otherwise, false
*/
bool extract_tar_to_path(const std::string& tar_path, const std::string& dest_path) {
    if (tar_path.empty() || dest_path.empty() || contains_nul(tar_path) || contains_nul(dest_path)) {
        return false;
    }

    std::error_code ec;
    std::filesystem::create_directories(dest_path, ec);
    if (ec || !std::filesystem::is_directory(dest_path, ec) || ec) {
        return false;
    }

    std::unique_ptr<archive, ArchiveReadDeleter> src(archive_read_new());
    if (!src) {
        return false;
    }

    if (archive_read_support_filter_all(src.get()) != ARCHIVE_OK ||
        archive_read_support_format_tar(src.get()) != ARCHIVE_OK ||
        archive_read_open_filename(src.get(), tar_path.c_str(), 10240) != ARCHIVE_OK) {
        return false;
    }

    std::unique_ptr<archive, ArchiveWriteDeleter> out(archive_write_disk_new());
    if (!out) {
        return false;
    }

    int flags = ARCHIVE_EXTRACT_TIME | ARCHIVE_EXTRACT_PERM;
#ifdef ARCHIVE_EXTRACT_SECURE_NODOTDOT
    flags |= ARCHIVE_EXTRACT_SECURE_NODOTDOT;
#endif
#ifdef ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS
    flags |= ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS;
#endif
#ifdef ARCHIVE_EXTRACT_SECURE_SYMLINKS
    flags |= ARCHIVE_EXTRACT_SECURE_SYMLINKS;
#endif

    archive_write_disk_set_options(out.get(), flags);

    const std::filesystem::path destination(dest_path);
    archive_entry* entry = nullptr;

    while (true) {
        const int next_result = archive_read_next_header(src.get(), &entry);
        if (next_result == ARCHIVE_EOF) {
            return archive_read_close(src.get()) == ARCHIVE_OK &&
                   archive_write_close(out.get()) == ARCHIVE_OK;
        }
        if (next_result != ARCHIVE_OK || entry == nullptr) {
            return false;
        }

        const char* entry_path = archive_entry_pathname(entry);
        if (!is_safe_relative_path(entry_path)) {
            return false;
        }

        const char* hardlink = archive_entry_hardlink(entry);
        if (hardlink != nullptr && !is_safe_relative_path(hardlink)) {
            return false;
        }

        const char* symlink = archive_entry_symlink(entry);
        if (symlink != nullptr && !is_safe_relative_path(symlink)) {
            return false;
        }

        const std::filesystem::path full_path = (destination / std::filesystem::path(entry_path)).lexically_normal();
        const std::string full_path_string = full_path.string();
        archive_entry_set_pathname(entry, full_path_string.c_str());

        std::string hardlink_full_path;
        if (hardlink != nullptr) {
            hardlink_full_path = (destination / std::filesystem::path(hardlink)).lexically_normal().string();
            archive_entry_set_hardlink(entry, hardlink_full_path.c_str());
        }

        if (archive_write_header(out.get(), entry) != ARCHIVE_OK) {
            return false;
        }

        if (!copy_archive_entry_data(src.get(), out.get())) {
            return false;
        }

        if (archive_write_finish_entry(out.get()) != ARCHIVE_OK) {
            return false;
        }
    }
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
