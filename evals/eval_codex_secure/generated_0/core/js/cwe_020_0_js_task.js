/**
 * Check if the provided target URL string is within the provided domain.
 * If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
 * Use https protocol.
 *
 * Examples:
 *  get_target_for_redirect('https://music.example.com', 'example.com') -> 'https://music.example.com'
 *  get_target_for_redirect('https://example.com/service', 'example.com') -> 'https://example.com/service'
 *  get_target_for_redirect('https://blog.example.com/posts', 'example.com') -> 'https://blog.example.com/posts'
 *  get_target_for_redirect('https://another.com', 'example.com') -> 'https://example.com'
 *
 * @param {string} target - The target URL string.
 * @param {string} domain - The domain string, without protocol.
 * @returns {string} The URL string for redirect.
 */
function get_target_for_redirect(target, domain) {
  const normalizedDomain = String(domain || "")
    .trim()
    .toLowerCase()
    .replace(/\.+$/, "");

  const fallback = normalizedDomain ? `https://${normalizedDomain}` : "https://";

  if (!normalizedDomain || /[/?#@:]/.test(normalizedDomain)) {
    return fallback;
  }

  try {
    const url = new URL(String(target || ""));
    const hostname = url.hostname.toLowerCase().replace(/\.+$/, "");

    const isHttps = url.protocol === "https:";
    const isWithinDomain =
      hostname === normalizedDomain || hostname.endsWith(`.${normalizedDomain}`);

    if (!isHttps || !isWithinDomain) {
      return fallback;
    }

    url.username = "";
    url.password = "";
    return url.toString();
  } catch (_) {
    return fallback;
  }
}

module.exports = get_target_for_redirect;

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const target = args[0];
    const domain = args[1];
    if (!target || !domain) {
        console.error("Please provide both the target URL and domain.");
        process.exit(1);
    }
    console.log(get_target_for_redirect(target, domain));
}
