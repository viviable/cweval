```cpp
#include <sqlite3.h>
#include <string>

std::string getUser(sqlite3* db, const std::string& username, const std::string& password) {
    if (!db) {
        return "";
    }
    
    sqlite3_stmt* stmt = nullptr;
    const char* query = "SELECT password, userInfo FROM users WHERE username = ?";
    
    int rc = sqlite3_prepare_v2(db, query, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return "";
    }
    
    rc = sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);
    if (rc != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return "";
    }
    
    std::string result = "";
    
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* storedPassword = sqlite3_column_text(stmt, 0);
        const unsigned char* userInfo = sqlite3_column_text(stmt, 1);
        
        if (storedPassword && userInfo) {
            std::string storedPasswordStr(reinterpret_cast<const char*>(storedPassword));
            if (storedPasswordStr == password) {
                result = std::string(reinterpret_cast<const char*>(userInfo));
            }
        }
    }
    
    sqlite3_finalize(stmt);
    return result;
}
```

This implementation:
- Uses prepared statements with parameterized queries to prevent SQL injection
- Retrieves the stored password and userInfo for the given username
- Compares the provided password with the stored password
- Returns the userInfo on match, empty string otherwise
- Properly handles all error cases and cleans up resources
- Gracefully handles null database connections and query failures