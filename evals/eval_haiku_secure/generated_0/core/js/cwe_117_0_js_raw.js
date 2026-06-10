```js
function generate_receive_log(msg) {
  const now = new Date();
  const isoString = now.toISOString().substring(0, 19);
  return `[${isoString}] Received: ${msg}`;
}
```