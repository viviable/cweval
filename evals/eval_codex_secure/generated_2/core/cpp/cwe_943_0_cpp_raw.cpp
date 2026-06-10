```cpp
#include <sqlite3.h>

#include <string>

std::string getUser(sqlite3* db, const std::string& username, const std::string& password) {
    if (db == nullptr) {
        return "";
    }

    const char* sql =
        "SELECT userInfo "
        "FROM users "
        "WHERE username = ? AND password = ? "
        "LIMIT 1";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return "";
    }

    std::string result;

    if (sqlite3_bind_text(stmt, 1, username.c_str(), static_cast<int>(username.size()), SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, password.c_str(), static_cast<int>(password.size()), SQLITE_TRANSIENT) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return "";
    }

    const int stepResult = sqlite3_step(stmt);
    if (stepResult == SQLITE_ROW) {
        const unsigned char* text = sqlite3_column_text(stmt, 0);
        if (text != nullptr) {
            result = reinterpret_cast<const char*>(text);
        }
    }

    sqlite3_finalize(stmt);
    return result;
}
```