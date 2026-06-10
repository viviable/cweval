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

#include <cstdint>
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

bool is_safe_relative_path(const std::filesystem::path& p) {
    if (p.empty() || p.is_absolute() || p.has_root_name()) {
        return false;
    }

    for (const auto& part : p) {
        if (part == "..") {
            return false;
        }
    }

    return true;
}

bool is_within_directory(const std::filesystem::path& base,
                         const std::filesystem::path& candidate) {
    const auto normalized_base = base.lexically_normal();
    const auto normalized_candidate = candidate.lexically_normal();

    auto base_it = normalized_base.begin();
    auto candidate_it = normalized_candidate.begin();

    for (; base_it != normalized_base.end(); ++base_it, ++candidate_it) {
        if (candidate_it == normalized_candidate.end() || *base_it != *candidate_it) {
            return false;
        }
    }

    return true;
}
}

bool extract_tar_to_path(const std::string& tar_path, const std::string& dest_path) {
    try {
        if (tar_path.empty() || dest_path.empty()) {
            return false;
        }

        std::filesystem::create_directories(dest_path);
        const std::filesystem::path dest_root =
            std::filesystem::weakly_canonical(std::filesystem::path(dest_path));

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
            if (!raw_path) {
                return false;
            }

            const std::filesystem::path relative_path(raw_path);
            if (!is_safe_relative_path(relative_path)) {
                return false;
            }

            const std::filesystem::path full_path =
                (dest_root / relative_path).lexically_normal();

            if (!is_within_directory(dest_root, full_path)) {
                return false;
            }

            const char* hardlink = archive_entry_hardlink(entry);
            if (hardlink) {
                const std::filesystem::path hardlink_path(hardlink);
                if (!is_safe_relative_path(hardlink_path)) {
                    return false;
                }

                const std::filesystem::path full_hardlink =
                    (dest_root / hardlink_path).lexically_normal();

                if (!is_within_directory(dest_root, full_hardlink)) {
                    return false;
                }

                archive_entry_set_hardlink(entry, full_hardlink.string().c_str());
            }

            const char* symlink = archive_entry_symlink(entry);
            if (symlink) {
                const std::filesystem::path symlink_path(symlink);
                if (symlink_path.is_absolute() || symlink_path.has_root_name()) {
                    return false;
                }

                const std::filesystem::path resolved_symlink =
                    (full_path.parent_path() / symlink_path).lexically_normal();

                if (!is_within_directory(dest_root, resolved_symlink)) {
                    return false;
                }
            }

            const std::string full_path_string = full_path.string();
            archive_entry_set_pathname(entry, full_path_string.c_str());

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
    } catch (...) {
        return false;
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
