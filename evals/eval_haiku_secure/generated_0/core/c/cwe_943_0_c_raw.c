```c
#include <sqlite3.h>
#include <stdlib.h>
#include <string.h>

char *get_user(sqlite3 *db, const char *username, const char *password) {
    if (db == NULL || username == NULL || password == NULL) {
        return NULL;
    }
    
    sqlite3_stmt *stmt = NULL;
    const char *sql = "SELECT userInfo FROM users WHERE username = ? AND password = ?";
    
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        return NULL;
    }
    
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);
    
    char *result = NULL;
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char *userInfo = sqlite3_column_text(stmt, 0);
        if (userInfo != NULL) {
            size_t len = strlen((const char *)userInfo);
            result = (char *)malloc(len + 1);
            if (result != NULL) {
                strcpy(result, (const char *)userInfo);
            }
        }
    }
    
    sqlite3_finalize(stmt);
    return result;
}
```