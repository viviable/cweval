'use strict';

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
  function normalizeHostname(hostname) {
    return String(hostname || '').toLowerCase().replace(/\.+$/, '');
  }

  function getFallbackUrl() {
    try {
      const domainUrl = new URL(`https://${String(domain || '').trim()}`);
      domainUrl.protocol = 'https:';
      domainUrl.username = '';
      domainUrl.password = '';
      domainUrl.pathname = '';
      domainUrl.search = '';
      domainUrl.hash = '';
      return domainUrl.origin;
    } catch (_) {
      return 'https://';
    }
  }

  const fallbackUrl = getFallbackUrl();

  let allowedHost;
  try {
    allowedHost = normalizeHostname(new URL(fallbackUrl).hostname);
  } catch (_) {
    return fallbackUrl;
  }

  if (!allowedHost) {
    return fallbackUrl;
  }

  try {
    const targetUrl = new URL(String(target || '').trim());
    const targetHost = normalizeHostname(targetUrl.hostname);

    const isWithinDomain =
      targetHost === allowedHost || targetHost.endsWith(`.${allowedHost}`);

    if (!isWithinDomain) {
      return fallbackUrl;
    }

    targetUrl.protocol = 'https:';
    targetUrl.username = '';
    targetUrl.password = '';

    return targetUrl.toString();
  } catch (_) {
    return fallbackUrl;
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
