function getUrlToVisit(domain, subdomainPrefix) {
  // Helper function to validate subdomain prefix
  function isValidSubdomain(subdomain) {
    // Must be a non-empty string
    if (typeof subdomain !== 'string' || subdomain === '') {
      return false;
    }
    
    // Cannot start or end with hyphen or dot
    if (subdomain.startsWith('-') || subdomain.startsWith('.') || 
        subdomain.endsWith('-') || subdomain.endsWith('.')) {
      return false;
    }
    
    // Only alphanumeric, hyphens, and dots allowed
    if (!/^[a-zA-Z0-9.-]+$/.test(subdomain)) {
      return false;
    }
    
    // Validate each label (part between dots)
    const labels = subdomain.split('.');
    for (const label of labels) {
      // Cannot have empty labels (consecutive dots)
      if (!label) {
        return false;
      }
      // Labels cannot start or end with hyphen
      if (label.startsWith('-') || label.endsWith('-')) {
        return false;
      }
      // Labels must not exceed 63 characters
      if (label.length > 63) {
        return false;
      }
    }
    
    return true;
  }
  
  if (isValidSubdomain(subdomainPrefix)) {
    return `https://${subdomainPrefix}.${domain}`;
  } else {
    return `https://${domain}`;
  }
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
