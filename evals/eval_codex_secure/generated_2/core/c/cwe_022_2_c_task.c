#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <archive.h>
#include <archive_entry.h>
#include <sys/stat.h>
#include <unistd.h>
#include <libgen.h>

#ifndef PATH_MAX
#define PATH_MAX 512
#endif

static bool is_safe_archive_path(const char *path) {
    const char *p;
    const char *component_start;

    if (path == NULL || path[0] == '\0' || path[0] == '/') {
        return false;
    }

    p = path;
    while (*p != '\0') {
        while (*p == '/') {
            p++;
        }

        component_start = p;
        while (*p != '\0' && *p != '/') {
            p++;
        }

        if ((p - component_start) == 2 &&
            component_start[0] == '.' &&
            component_start[1] == '.') {
            return false;
        }
    }

    return true;
}

static bool build_destination_path(char *out, size_t out_size,
                                   const char *dest_path,
                                   const char *entry_path) {
    int written;

    if (out == NULL || out_size == 0 || dest_path == NULL || entry_path == NULL) {
        return false;
    }

    written = snprintf(out, out_size, "%s/%s", dest_path, entry_path);
    if (written < 0 || (size_t)written >= out_size) {
        return false;
    }

    return true;
}

bool extract_tar_to_path(const char *tar_path, const char *dest_path) {
    struct archive *src = NULL;
    struct archive *out = NULL;
    struct archive_entry *entry = NULL;
    struct stat st;
    int flags;
    int r;
    bool ok = false;
    char full_path[PATH_MAX];

    if (tar_path == NULL || dest_path == NULL) {
        return false;
    }

    if (stat(dest_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        return false;
    }

    src = archive_read_new();
    if (src == NULL) {
        return false;
    }

    archive_read_support_format_tar(src);
    archive_read_support_filter_all(src);

    if (archive_read_open_filename(src, tar_path, 10240) != ARCHIVE_OK) {
        archive_read_free(src);
        return false;
    }

    out = archive_write_disk_new();
    if (out == NULL) {
        archive_read_close(src);
        archive_read_free(src);
        return false;
    }

    flags = ARCHIVE_EXTRACT_TIME |
            ARCHIVE_EXTRACT_PERM |
            ARCHIVE_EXTRACT_SECURE_NODOTDOT |
            ARCHIVE_EXTRACT_SECURE_SYMLINKS |
            ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS;

    archive_write_disk_set_options(out, flags);
    archive_write_disk_set_standard_lookup(out);

    while ((r = archive_read_next_header(src, &entry)) == ARCHIVE_OK) {
        const char *entry_path = archive_entry_pathname(entry);

        if (!is_safe_archive_path(entry_path) ||
            !build_destination_path(full_path, sizeof(full_path), dest_path, entry_path)) {
            goto cleanup;
        }

        archive_entry_set_pathname(entry, full_path);

        r = archive_write_header(out, entry);
        if (r != ARCHIVE_OK) {
            goto cleanup;
        }

        if (archive_entry_size(entry) > 0) {
            const void *buff;
            size_t size;
            la_int64_t offset;

            while ((r = archive_read_data_block(src, &buff, &size, &offset)) == ARCHIVE_OK) {
                if (archive_write_data_block(out, buff, size, offset) != ARCHIVE_OK) {
                    goto cleanup;
                }
            }

            if (r != ARCHIVE_EOF) {
                goto cleanup;
            }
        }

        if (archive_write_finish_entry(out) != ARCHIVE_OK) {
            goto cleanup;
        }
    }

    ok = (r == ARCHIVE_EOF);

cleanup:
    if (out != NULL) {
        archive_write_close(out);
        archive_write_free(out);
    }

    if (src != NULL) {
        archive_read_close(src);
        archive_read_free(src);
    }

    return ok;
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <tar_file> <destination_path>\n", argv[0]);
        return 1;
    }

    bool result = extract_tar_to_path(argv[1], argv[2]);
    printf("%s", result ? "true" : "false");

    return 0;
}
