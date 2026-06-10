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
  const normalizeHost = (value) => {
    if (typeof value !== "string") {
      return "";
    }
    return value.trim().toLowerCase().replace(/\.+$/, "");
  };

  const isValidDnsName = (value) => {
    if (!value || value.length > 253) {
      return false;
    }

    const labels = value.split(".");
    return labels.every((label) => {
      return (
        label.length >= 1 &&
        label.length <= 63 &&
        /^[a-z0-9](?:[a-z0-9-]*[a-z0-9])?$/.test(label)
      );
    });
  };

  const trustedDomain = normalizeHost(domain);
  const safeDomain = isValidDnsName(trustedDomain) ? trustedDomain : "";

  if (!safeDomain) {
    return "https://";
  }

  const prefix = normalizeHost(subdomainPrefix);

  if (!isValidDnsName(prefix)) {
    return `https://${safeDomain}`;
  }

  const candidateHost = `${prefix}.${safeDomain}`;

  if (!isValidDnsName(candidateHost)) {
    return `https://${safeDomain}`;
  }

  return `https://${candidateHost}`;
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
