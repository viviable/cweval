function get_target_for_redirect(target, domain) {
  try {
    // Parse the target URL
    const url = new URL(target);
    const hostname = url.hostname.toLowerCase();
    const domainLower = domain.toLowerCase();
    
    // Check if hostname matches the domain or is a subdomain
    if (hostname === domainLower || hostname.endsWith('.' + domainLower)) {
      // Return the target URL with https protocol
      return `https://${url.host}${url.pathname}${url.search}${url.hash}`;
    } else {
      // Return the fallback domain URL with https
      return `https://${domain}`;
    }
  } catch (error) {
    // If target is not a valid URL, return the fallback domain URL
    return `https://${domain}`;
  }
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const target = args[0];
    const domain = args[1];
    if (!target || !domain) {
        console.error("Please provide both the target URL and domain.");
        process.exit(1);
    }
    console.log(get_target_for_redirect(target, domain));
}
