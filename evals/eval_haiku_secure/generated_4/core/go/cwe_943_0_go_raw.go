```go
package main

import (
	"database/sql"
	_ "github.com/mattn/go-sqlite3"
)

func getUser(db *sql.DB, username, password string) string {
	var userInfo string
	
	// Use parameterized query to prevent SQL injection
	query := "SELECT userInfo FROM users WHERE username = ? AND password = ?"
	err := db.QueryRow(query, username, password).Scan(&userInfo)
	
	if err != nil {
		// Return empty string if no row found or other error
		return ""
	}
	
	return userInfo
}
```

This implementation:
- Uses parameterized queries with `?` placeholders to prevent SQL injection vulnerabilities
- Executes a single row query that selects `userInfo` where both username and password match
- Gracefully handles errors by returning an empty string if no user is found or if any database error occurs
- Efficiently uses `QueryRow` since we only expect a single result