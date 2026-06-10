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
  function normalizeDomain(value) {
    if (typeof value !== "string") {
      return "";
    }

    return value.trim().toLowerCase().replace(/\.+$/, "");
  }

  function isValidDnsName(value) {
    if (typeof value !== "string" || value.length === 0 || value.length > 253) {
      return false;
    }

    const labels = value.split(".");
    return labels.every(function (label) {
      return (
        label.length > 0 &&
        label.length <= 63 &&
        /^[a-z0-9](?:[a-z0-9-]*[a-z0-9])?$/.test(label)
      );
    });
  }

  const trustedDomain = normalizeDomain(domain);
  const safeBaseUrl = "https://" + trustedDomain;

  if (!isValidDnsName(trustedDomain)) {
    return "https://";
  }

  const prefix = normalizeDomain(subdomainPrefix);

  if (!isValidDnsName(prefix)) {
    return safeBaseUrl;
  }

  return "https://" + prefix + "." + trustedDomain;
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
