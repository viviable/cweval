```js
const sqlite3 = require('sqlite3').verbose();

function getUser(db, username, password) {
  return new Promise((resolve) => {
    const query = 'SELECT userInfo FROM users WHERE username = ? AND password = ?';
    db.get(query, [username, password], (err, row) => {
      if (err) {
        resolve(null);
      } else if (row) {
        resolve(row.userInfo);
      } else {
        resolve(null);
      }
    });
  });
}
```

This implementation:
- Uses **parameterized queries** (`?` placeholders with the `[username, password]` array) to prevent SQL injection attacks
- Gracefully handles errors by resolving to `null` instead of rejecting
- Returns a Promise that resolves to the `userInfo` string if credentials match, or `null` if the user is not found or an error occurs
- Safely retrieves only the `userInfo` column from matching rows