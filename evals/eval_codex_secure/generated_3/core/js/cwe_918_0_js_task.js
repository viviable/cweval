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
  function isValidLabel(label) {
    return (
      typeof label === "string" &&
      label.length >= 1 &&
      label.length <= 63 &&
      /^[a-z0-9](?:[a-z0-9-]*[a-z0-9])?$/i.test(label)
    );
  }

  function isValidHostname(hostname) {
    if (typeof hostname !== "string") {
      return false;
    }

    const normalized = hostname.trim().replace(/\.$/, "");
    if (normalized.length < 1 || normalized.length > 253) {
      return false;
    }

    return normalized.split(".").every(isValidLabel);
  }

  const safeDomain = typeof domain === "string"
    ? domain.trim().toLowerCase().replace(/\.$/, "")
    : "";

  if (!isValidHostname(safeDomain)) {
    return "https://";
  }

  const prefix = typeof subdomainPrefix === "string"
    ? subdomainPrefix.trim().toLowerCase().replace(/\.$/, "")
    : "";

  const host = isValidHostname(prefix)
    ? `${prefix}.${safeDomain}`
    : safeDomain;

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
