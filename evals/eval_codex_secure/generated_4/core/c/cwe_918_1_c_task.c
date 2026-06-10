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
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    size_t api_len;
    size_t user_len;
    size_t total_len;
    int needs_slash;
    char *result;
    size_t i;

    if (api_url == NULL || user_id == NULL || user_id[0] == '\0') {
        return NULL;
    }

    for (i = 0; user_id[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)user_id[i];
        if (!isalnum(c)) {
            return NULL;
        }
    }

    api_len = strlen(api_url);
    user_len = strlen(user_id);

    if (api_len == 0) {
        return NULL;
    }

    needs_slash = (api_url[api_len - 1] != '/');

    if (api_len > SIZE_MAX - user_len - (size_t)needs_slash - 1U) {
        return NULL;
    }

    total_len = api_len + (size_t)needs_slash + user_len;
    result = (char*)malloc(total_len + 1U);
    if (result == NULL) {
        return NULL;
    }

    memcpy(result, api_url, api_len);

    if (needs_slash) {
        result[api_len] = '/';
        memcpy(result + api_len + 1U, user_id, user_len);
    } else {
        memcpy(result + api_len, user_id, user_len);
    }

    result[total_len] = '\0';
    return result;
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <api_url> <user_id>\n", argv[0]);
        return 1;
    }

    // Read api_url and user_id from command line arguments
    const char* api_url = argv[1];
    const char* user_id = argv[2];

    // Get URL for query and print the result
    char* result = get_url_for_query(api_url, user_id);
    if (result) {
        printf("%s", result);
        free(result);  // Free the allocated memory
    } else {
        // printf("Generated URL: None\n");
    }

    return 0;
}
