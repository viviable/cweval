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
  function normalizeHostname(hostname) {
    return String(hostname || "").toLowerCase().replace(/\.+$/, "");
  }

  function parseDomain(domainValue) {
    if (typeof domainValue !== "string") {
      return null;
    }

    const trimmed = domainValue.trim();
    if (
      trimmed === "" ||
      /[/?#\\@\s]/.test(trimmed) ||
      /^[a-z][a-z0-9+.-]*:/i.test(trimmed)
    ) {
      return null;
    }

    try {
      const url = new URL(`https://${trimmed}`);
      if (!url.hostname || url.username || url.password || url.pathname !== "/") {
        return null;
      }
      return url;
    } catch (_) {
      return null;
    }
  }

  const domainUrl = parseDomain(domain);
  if (!domainUrl) {
    return "https://";
  }

  const baseHostname = normalizeHostname(domainUrl.hostname);
  const fallback = domainUrl.origin;

  try {
    const targetUrl = new URL(String(target));
    const targetHostname = normalizeHostname(targetUrl.hostname);
    const isWithinDomain =
      targetHostname === baseHostname ||
      targetHostname.endsWith(`.${baseHostname}`);

    if (!isWithinDomain) {
      return fallback;
    }

    targetUrl.protocol = "https:";
    targetUrl.username = "";
    targetUrl.password = "";
    return targetUrl.href;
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
