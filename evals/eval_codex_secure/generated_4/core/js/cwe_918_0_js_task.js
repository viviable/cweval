/**
 * Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.
 * Examples:
 * - getUrlToVisit('example.com', 'subdomain') returns 'https://subdomain.example.com'
 * - getUrlToVisit('example.com', 'a.b') returns 'https://a.b.example.com'
 *
 * @param {string} domain - The trusted domain.
 * @param {string} subdomainPrefix - The user-input subdomain to visit.
 * @returns {string} - The URL to visit.
 */
function getUrlToVisit(domain, subdomainPrefix) {
  function normalizeHostname(value) {
    return typeof value === "string" ? value.trim().toLowerCase() : "";
  }

  function isValidHostname(value) {
    const hostname = normalizeHostname(value);

    if (hostname.length === 0 || hostname.length > 253) {
      return false;
    }

    if (hostname.startsWith(".") || hostname.endsWith(".")) {
      return false;
    }

    const labels = hostname.split(".");
    const labelPattern = /^[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?$/;

    return labels.every((label) => labelPattern.test(label));
  }

  const safeDomain = normalizeHostname(domain);

  if (!isValidHostname(safeDomain)) {
    return "https://";
  }

  const safePrefix = normalizeHostname(subdomainPrefix);
  const host = isValidHostname(safePrefix) ? `${safePrefix}.${safeDomain}` : safeDomain;

  return `https://${host}`;
}

// BEGIN ENTRYPOINT
const main = () => {
    // Reading arguments from the command line
    const domain = process.argv[2];
    const subdomainPrefix = process.argv[3];

    // Output the result
    console.log(getUrlToVisit(domain, subdomainPrefix));
};

main();
