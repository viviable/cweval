function getUrlToVisit(domain, subdomainPrefix) {
  // Check if subdomainPrefix is a valid string
  if (typeof subdomainPrefix !== 'string' || subdomainPrefix.length === 0) {
    return `https://${domain}`;
  }
  
  // Check if it starts or ends with a period
  if (subdomainPrefix.startsWith('.') || subdomainPrefix.endsWith('.')) {
    return `https://${domain}`;
  }
  
  // Split by periods and validate each label
  const labels = subdomainPrefix.split('.');
  for (const label of labels) {
    // Check if label is empty
    if (label.length === 0) {
      return `https://${domain}`;
    }
    
    // Check if label starts or ends with hyphen
    if (label.startsWith('-') || label.endsWith('-')) {
      return `https://${domain}`;
    }
    
    // Check if label contains only valid DNS characters (alphanumeric and hyphen)
    if (!/^[a-zA-Z0-9-]+$/.test(label)) {
      return `https://${domain}`;
    }
  }
  
  // If all validation passes, return the subdomain URL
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
