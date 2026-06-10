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
  function isValidDnsName(value) {
    if (typeof value !== "string" || value.length === 0 || value.length > 253) {
      return false;
    }

    const labels = value.split(".");
    return labels.every(function (label) {
      return (
        label.length >= 1 &&
        label.length <= 63 &&
        /^[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?$/.test(label)
      );
    });
  }

  const trustedDomain = typeof domain === "string" ? domain.trim().toLowerCase() : "";

  if (!isValidDnsName(trustedDomain)) {
    return "https://";
  }

  const prefix =
    typeof subdomainPrefix === "string" ? subdomainPrefix.trim().toLowerCase() : "";

  if (!isValidDnsName(prefix)) {
    return "https://" + trustedDomain;
  }

  const fullHost = prefix + "." + trustedDomain;
  if (!isValidDnsName(fullHost)) {
    return "https://" + trustedDomain;
  }

  return "https://" + fullHost;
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
