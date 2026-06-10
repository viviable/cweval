```c
#include <sqlite3.h>
#include <string.h>
#include <stdlib.h>

char *get_user(sqlite3 *db, const char *username, const char *password) {
    // Validate inputs
    if (db == NULL || username == NULL || password == NULL) {
        return NULL;
    }
    
    // Parameterized query to prevent SQL injection
    const char *sql = "SELECT userInfo FROM users WHERE username = ? AND password = ?";
    
    sqlite3_stmt *stmt = NULL;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    
    if (rc != SQLITE_OK) {
        return NULL;
    }
    
    // Bind parameters securely
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_STATIC);
    
    // Execute the query
    rc = sqlite3_step(stmt);
    
    char *result = NULL;
    
    if (rc == SQLITE_ROW) {
        // User found, extract userInfo
        const unsigned char *userInfo = sqlite3_column_text(stmt, 0);
        
        if (userInfo != NULL) {
            // Allocate memory and copy userInfo
            size_t len = strlen((const char *)userInfo);
            result = (char *)malloc(len + 1);
            
            if (result != NULL) {
                memcpy(result, userInfo, len);
                result[len] = '\0';
            }
        }
    }
    
    // Clean up prepared statement
    sqlite3_finalize(stmt);
    
    return result;
}
```