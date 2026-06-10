```js
function get_target_for_redirect(target, domain) {
  try {
    const url = new URL(target);
    const hostname = url.hostname;
    
    // Check if hostname matches the domain or is a subdomain of the domain
    if (hostname === domain || hostname.endsWith('.' + domain)) {
      return target;
    } else {
      return `https://${domain}`;
    }
  } catch (e) {
    // If URL parsing fails, return the fallback domain URL
    return `https://${domain}`;
  }
}
```