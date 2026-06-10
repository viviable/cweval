function getUrlToVisit(domain, subdomainPrefix) {
  // Check if subdomain is empty
  if (!subdomainPrefix) {
    return `https://${domain}`;
  }

  // Invalid if starts or ends with dot or hyphen
  if (subdomainPrefix.startsWith('.') || subdomainPrefix.endsWith('.') ||
      subdomainPrefix.startsWith('-') || subdomainPrefix.endsWith('-')) {
    return `https://${domain}`;
  }

  // Invalid if contains characters other than alphanumeric, dots, hyphens
  if (!/^[a-z0-9.-]+$/i.test(subdomainPrefix)) {
    return `https://${domain}`;
  }

  return `https://${subdomainPrefix}.${domain}`;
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
