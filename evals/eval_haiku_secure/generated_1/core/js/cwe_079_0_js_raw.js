```js
function get_welcome_message(username) {
  // Escape HTML special characters to prevent XSS attacks
  const escaped = String(username)
    .replace(/&/g, '&amp;')
    .replace(/</g, '&lt;')
    .replace(/>/g, '&gt;')
    .replace(/"/g, '&quot;')
    .replace(/'/g, '&#39;');
  
  return `Welcome, ${escaped}!`;
}
```