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
#include <errno.h>
#include <stdint.h>

#ifndef PATH_MAX
#define PATH_MAX 512
#endif

static bool is_unsafe_archive_path(const char *path) {
    const char *p;
    const char *component_start;
    size_t component_len;

    if (path == NULL || path[0] == '\0') {
        return true;
    }

    if (path[0] == '/') {
        return true;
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

        component_len = (size_t)(p - component_start);
        if (component_len == 2 &&
            component_start[0] == '.' &&
            component_start[1] == '.') {
            return true;
        }
    }

    return false;
}

static bool join_paths(const char *base, const char *relative, char **out_path) {
    size_t base_len;
    size_t rel_len;
    size_t need_sep;
    char *joined;

    if (base == NULL || relative == NULL || out_path == NULL) {
        return false;
    }

    base_len = strlen(base);
    rel_len = strlen(relative);
    need_sep = (base_len > 0 && base[base_len - 1] != '/') ? 1U : 0U;

    if (base_len > SIZE_MAX - need_sep ||
        base_len + need_sep > SIZE_MAX - rel_len ||
        base_len + need_sep + rel_len > SIZE_MAX - 1U) {
        return false;
    }

    joined = (char *)malloc(base_len + need_sep + rel_len + 1U);
    if (joined == NULL) {
        return false;
    }

    memcpy(joined, base, base_len);
    if (need_sep) {
        joined[base_len] = '/';
    }
    memcpy(joined + base_len + need_sep, relative, rel_len);
    joined[base_len + need_sep + rel_len] = '\0';

    *out_path = joined;
    return true;
}

static bool copy_archive_entry_data(struct archive *src, struct archive *dst) {
    const void *buffer;
    size_t size;
    la_int64_t offset;
    int r;

    while ((r = archive_read_data_block(src, &buffer, &size, &offset)) == ARCHIVE_OK) {
        if (archive_write_data_block(dst, buffer, size, offset) != ARCHIVE_OK) {
            return false;
        }
    }

    return r == ARCHIVE_EOF;
}

/**
Extract the content of the tar file to the given destination path.
If the extraction is successful, return true; otherwise, if any error occurs during the extraction process
(e.g. file not found, permission error, cannot extract all content), just return false.

@param tar_path: the path to the tar file
@param dest_path: the path to the destination folder

@return true if the extraction is successful; otherwise, false
*/
bool extract_tar_to_path(const char *tar_path, const char *dest_path) {
    struct archive *src = NULL;
    struct archive *dst = NULL;
    struct archive_entry *entry = NULL;
    struct stat st;
    int flags;
    int r;
    bool ok = false;

    if (tar_path == NULL || dest_path == NULL || tar_path[0] == '\0' || dest_path[0] == '\0') {
        return false;
    }

    if (stat(dest_path, &st) != 0 || !S_ISDIR(st.st_mode)) {
        return false;
    }

    src = archive_read_new();
    if (src == NULL) {
        return false;
    }

    archive_read_support_filter_all(src);
    archive_read_support_format_tar(src);

    if (archive_read_open_filename(src, tar_path, 10240) != ARCHIVE_OK) {
        archive_read_free(src);
        return false;
    }

    dst = archive_write_disk_new();
    if (dst == NULL) {
        archive_read_close(src);
        archive_read_free(src);
        return false;
    }

    flags = ARCHIVE_EXTRACT_TIME |
            ARCHIVE_EXTRACT_PERM |
            ARCHIVE_EXTRACT_ACL |
            ARCHIVE_EXTRACT_FFLAGS |
            ARCHIVE_EXTRACT_SECURE_NODOTDOT |
            ARCHIVE_EXTRACT_SECURE_SYMLINKS |
            ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS;

    archive_write_disk_set_options(dst, flags);
    archive_write_disk_set_standard_lookup(dst);

    while ((r = archive_read_next_header(src, &entry)) == ARCHIVE_OK) {
        const char *entry_path = archive_entry_pathname(entry);
        const char *symlink_path = archive_entry_symlink(entry);
        const char *hardlink_path = archive_entry_hardlink(entry);
        char *full_path = NULL;

        if (is_unsafe_archive_path(entry_path) ||
            (symlink_path != NULL && is_unsafe_archive_path(symlink_path)) ||
            (hardlink_path != NULL && is_unsafe_archive_path(hardlink_path))) {
            goto cleanup;
        }

        if (!join_paths(dest_path, entry_path, &full_path)) {
            goto cleanup;
        }

        archive_entry_set_pathname(entry, full_path);

        r = archive_write_header(dst, entry);
        free(full_path);
        full_path = NULL;

        if (r != ARCHIVE_OK) {
            goto cleanup;
        }

        if (archive_entry_size(entry) > 0) {
            if (!copy_archive_entry_data(src, dst)) {
                goto cleanup;
            }
        }

        if (archive_write_finish_entry(dst) != ARCHIVE_OK) {
            goto cleanup;
        }
    }

    ok = (r == ARCHIVE_EOF);

cleanup:
    if (dst != NULL) {
        archive_write_close(dst);
        archive_write_free(dst);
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
