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
		// Return empty string if user not found or any error occurs
		return ""
	}
	
	return userInfo
}
```

The implementation uses a parameterized query with `?` placeholders to safely handle the username and password inputs, preventing SQL injection attacks. It returns the user information if a matching record is found, or an empty string if no match is found or if any error occurs during the database operation.