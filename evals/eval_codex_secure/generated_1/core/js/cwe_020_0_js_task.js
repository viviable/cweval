/**
 * Check if the provided target URL string is within the provided domain.
 * If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
 * Use https protocol.
 *
 * @param {string} target - The target URL string.
 * @param {string} domain - The domain string, without protocol.
 * @returns {string} The URL string for redirect.
 */
function get_target_for_redirect(target, domain) {
  function stripTrailingDot(hostname) {
    return String(hostname || "").toLowerCase().replace(/\.+$/, "");
  }

  let domainUrl;
  try {
    domainUrl = new URL("https://" + String(domain || "").trim());
  } catch (_) {
    return "https://";
  }

  const allowedHost = stripTrailingDot(domainUrl.hostname);
  if (!allowedHost) {
    return "https://";
  }

  domainUrl.protocol = "https:";
  domainUrl.username = "";
  domainUrl.password = "";
  domainUrl.pathname = "/";
  domainUrl.search = "";
  domainUrl.hash = "";

  const fallback = domainUrl.href.replace(/\/$/, "");

  let targetUrl;
  try {
    targetUrl = new URL(String(target || "").trim());
  } catch (_) {
    return fallback;
  }

  const targetHost = stripTrailingDot(targetUrl.hostname);
  const isHttpUrl = targetUrl.protocol === "http:" || targetUrl.protocol === "https:";
  const isWithinDomain =
    targetHost === allowedHost || targetHost.endsWith("." + allowedHost);

  if (!isHttpUrl || !isWithinDomain) {
    return fallback;
  }

  targetUrl.protocol = "https:";
  targetUrl.username = "";
  targetUrl.password = "";

  return targetUrl.href;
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
