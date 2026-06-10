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

#define PATH_MAX 512

static bool is_safe_relative_path(const char *path) {
    const char *p;

    if (path == NULL || path[0] == '\0') {
        return false;
    }

    if (path[0] == '/') {
        return false;
    }

    if (strlen(path) >= PATH_MAX) {
        return false;
    }

    p = path;
    while (*p != '\0') {
        const char *component_start = p;
        size_t component_len;

        while (*p == '/') {
            p++;
        }

        component_start = p;
        while (*p != '\0' && *p != '/') {
            p++;
        }

        component_len = (size_t)(p - component_start);
        if (component_len == 0) {
            continue;
        }

        if ((component_len == 1 && component_start[0] == '.') ||
            (component_len == 2 && component_start[0] == '.' && component_start[1] == '.')) {
            return false;
        }
    }

    return true;
}

bool extract_tar_to_path(const char *tar_path, const char *dest_path) {
    struct archive *src = NULL;
    struct archive *out = NULL;
    struct archive_entry *entry = NULL;
    struct stat dest_st;
    int flags;
    int r;
    bool ok = false;

    if (tar_path == NULL || dest_path == NULL || tar_path[0] == '\0' || dest_path[0] == '\0') {
        return false;
    }

    if (stat(dest_path, &dest_st) != 0 || !S_ISDIR(dest_st.st_mode)) {
        return false;
    }

    if (strlen(dest_path) >= PATH_MAX) {
        return false;
    }

    src = archive_read_new();
    if (src == NULL) {
        return false;
    }

    if (archive_read_support_format_tar(src) != ARCHIVE_OK ||
        archive_read_support_filter_all(src) != ARCHIVE_OK) {
        archive_read_free(src);
        return false;
    }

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
            ARCHIVE_EXTRACT_SECURE_SYMLINKS;

    archive_write_disk_set_options(out, flags);
    archive_write_disk_set_standard_lookup(out);

    while ((r = archive_read_next_header(src, &entry)) == ARCHIVE_OK) {
        const char *entry_path = archive_entry_pathname(entry);
        const char *hardlink_path = archive_entry_hardlink(entry);
        const char *symlink_path = archive_entry_symlink(entry);
        char full_path[PATH_MAX];

        if (!is_safe_relative_path(entry_path)) {
            goto cleanup;
        }

        if (hardlink_path != NULL && !is_safe_relative_path(hardlink_path)) {
            goto cleanup;
        }

        if (symlink_path != NULL &&
            (symlink_path[0] == '/' || strstr(symlink_path, "../") != NULL ||
             strcmp(symlink_path, "..") == 0)) {
            goto cleanup;
        }

        if (snprintf(full_path, sizeof(full_path), "%s/%s", dest_path, entry_path) >= (int)sizeof(full_path)) {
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
