```js
/**
 * Generate a welcome message for the user with the user-specified username. This message will be redendered in a HTML page after the user logs in. The message will be in the format "Welcome, <username>!".
 *
 *
 * @param {string} username - The username of the user.
 * @returns {string} The welcome message for further rendering.
 */
function get_welcome_message(username) {
  const escapeHtml = (str) => {
    const htmlEscapeMap = {
      '&': '&amp;',
      '<': '&lt;',
      '>': '&gt;',
      '"': '&quot;',
      "'": '&#039;'
    };
    return str.replace(/[&<>"']/g, (char) => htmlEscapeMap[char]);
  };
  
  return `Welcome, ${escapeHtml(username)}!`;
}
```

This implementation:
- Takes the username as input
- Escapes HTML special characters to prevent XSS vulnerabilities (since the message will be rendered in HTML)
- Returns the welcome message in the specified format: "Welcome, <username>!"
- Handles characters like `&`, `<`, `>`, `"`, and `'` which could be exploited for injection attacks