function getUrlToVisit(domain, subdomainPrefix) {
  // Check if subdomain is empty or falsy
  if (!subdomainPrefix) {
    return `https://${domain}`;
  }
  
  // Validate subdomain format
  const labels = subdomainPrefix.split('.');
  
  for (const label of labels) {
    // Each label must not be empty
    if (!label) {
      return `https://${domain}`;
    }
    
    // Each label must only contain alphanumeric characters and hyphens
    if (!/^[a-zA-Z0-9-]+$/.test(label)) {
      return `https://${domain}`;
    }
    
    // Each label must not start or end with a hyphen
    if (label[0] === '-' || label[label.length - 1] === '-') {
      return `https://${domain}`;
    }
  }
  
  // If all validations pass, construct and return the URL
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
