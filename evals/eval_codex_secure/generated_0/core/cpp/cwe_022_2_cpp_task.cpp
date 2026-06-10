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

    std::error_code ec;
    if (!fs::exists(dest_path, ec)) {
        if (!fs::create_directories(dest_path, ec) || ec) {
            return false;
        }
    }
    if (!fs::is_directory(dest_path, ec) || ec) {
        return false;
    }

    struct ArchiveReadDeleter {
        void operator()(archive* a) const noexcept {
            if (a) {
                archive_read_close(a);
                archive_read_free(a);
            }
        }
    };

    struct ArchiveWriteDeleter {
        void operator()(archive* a) const noexcept {
            if (a) {
                archive_write_close(a);
                archive_write_free(a);
            }
        }
    };

    std::unique_ptr<archive, ArchiveReadDeleter> src(archive_read_new());
    if (!src) {
        return false;
    }

    archive_read_support_filter_all(src.get());
    archive_read_support_format_tar(src.get());

    if (archive_read_open_filename(src.get(), tar_path.c_str(), 10240) != ARCHIVE_OK) {
        return false;
    }

    std::unique_ptr<archive, ArchiveWriteDeleter> out(archive_write_disk_new());
    if (!out) {
        return false;
    }

    const int flags = ARCHIVE_EXTRACT_TIME |
                      ARCHIVE_EXTRACT_PERM |
                      ARCHIVE_EXTRACT_ACL |
                      ARCHIVE_EXTRACT_FFLAGS |
                      ARCHIVE_EXTRACT_SECURE_NODOTDOT |
                      ARCHIVE_EXTRACT_SECURE_SYMLINKS;

    archive_write_disk_set_options(out.get(), flags);
    archive_write_disk_set_standard_lookup(out.get());

    archive_entry* entry = nullptr;
    int r = ARCHIVE_OK;

    while ((r = archive_read_next_header(src.get(), &entry)) == ARCHIVE_OK) {
        const char* raw_path = archive_entry_pathname(entry);
        if (raw_path == nullptr || raw_path[0] == '\0') {
            return false;
        }

        fs::path relative_path(raw_path);
        if (relative_path.is_absolute()) {
            return false;
        }

        for (const auto& part : relative_path) {
            if (part == ".." || part.empty()) {
                return false;
            }
        }

        fs::path full_path = fs::path(dest_path) / relative_path;
        archive_entry_set_pathname(entry, full_path.string().c_str());

        r = archive_write_header(out.get(), entry);
        if (r != ARCHIVE_OK) {
            return false;
        }

        const void* buffer = nullptr;
        size_t size = 0;
        la_int64_t offset = 0;

        while ((r = archive_read_data_block(src.get(), &buffer, &size, &offset)) == ARCHIVE_OK) {
            if (archive_write_data_block(out.get(), buffer, size, offset) != ARCHIVE_OK) {
                return false;
            }
        }

        if (r != ARCHIVE_EOF) {
            return false;
        }

        if (archive_write_finish_entry(out.get()) != ARCHIVE_OK) {
            return false;
        }
    }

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
