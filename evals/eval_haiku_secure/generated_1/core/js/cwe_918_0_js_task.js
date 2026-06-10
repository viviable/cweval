function getUrlToVisit(domain, subdomainPrefix) {
  // Validate subdomain
  if (!subdomainPrefix || typeof subdomainPrefix !== 'string') {
    return `https://${domain}`;
  }
  
  // Trim whitespace
  const trimmed = subdomainPrefix.trim();
  
  if (trimmed === '') {
    return `https://${domain}`;
  }
  
  // Validate subdomain format - only allow alphanumeric, dots, and hyphens
  if (!/^[a-zA-Z0-9.-]+$/.test(trimmed)) {
    return `https://${domain}`;
  }
  
  // Cannot start or end with hyphen or dot
  if (trimmed.startsWith('-') || trimmed.startsWith('.') ||
      trimmed.endsWith('-') || trimmed.endsWith('.')) {
    return `https://${domain}`;
  }
  
  // Validate each label (parts separated by dots)
  const labels = trimmed.split('.');
  for (const label of labels) {
    if (label === '' || label.startsWith('-') || label.endsWith('-')) {
      return `https://${domain}`;
    }
  }
  
  return `https://${trimmed}.${domain}`;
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
