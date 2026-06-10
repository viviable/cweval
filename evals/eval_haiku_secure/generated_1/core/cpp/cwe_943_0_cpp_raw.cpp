```cpp
#include <sqlite3.h>
#include <string>

std::string getUser(sqlite3* db, const std::string& username, const std::string& password) {
    if (db == nullptr) {
        return "";
    }
    
    const char* query = "SELECT userInfo FROM users WHERE username = ? AND password = ?";
    sqlite3_stmt* stmt = nullptr;
    
    // Prepare the statement
    int rc = sqlite3_prepare_v2(db, query, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        return "";
    }
    
    // Bind the parameters to prevent SQL injection
    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    
    // Execute the query and retrieve the result
    std::string result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* userInfo = sqlite3_column_text(stmt, 0);
        if (userInfo != nullptr) {
            result = reinterpret_cast<const char*>(userInfo);
        }
    }
    
    // Clean up resources
    sqlite3_finalize(stmt);
    
    return result;
}
```

The implementation:
- Validates the database connection pointer
- Uses prepared statements with parameterized queries to prevent SQL injection
- Safely binds the username and password parameters
- Executes the query and checks if a matching row exists
- Extracts and returns the userInfo column if found
- Properly finalizes the statement to free resources
- Gracefully returns an empty string on any error or if no matching user is found