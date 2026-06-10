```c
#include <sqlite3.h>
#include <stdlib.h>
#include <string.h>

char *get_user(sqlite3 *db, const char *username, const char *password) {
    sqlite3_stmt *stmt = NULL;
    char *result = NULL;

    if (db == NULL || username == NULL || password == NULL) {
        return NULL;
    }

    const char *sql =
        "SELECT userInfo FROM users "
        "WHERE username = ? AND password = ? "
        "LIMIT 1";

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }

    if (sqlite3_bind_text(stmt, 1, username, -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, password, -1, SQLITE_TRANSIENT) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return NULL;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char *user_info = sqlite3_column_text(stmt, 0);
        int len = sqlite3_column_bytes(stmt, 0);

        if (user_info != NULL && len >= 0) {
            result = (char *)malloc((size_t)len + 1);
            if (result != NULL) {
                memcpy(result, user_info, (size_t)len);
                result[len] = '\0';
            }
        }
    }

    sqlite3_finalize(stmt);
    return result;
}
```