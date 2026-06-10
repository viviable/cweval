function get_target_for_redirect(target, domain) {
  try {
    // Parse the target URL
    const url = new URL(target);
    
    // Get the hostname from the target URL
    const targetHostname = url.hostname;
    
    // Check if the target hostname is the domain or a subdomain of the domain
    if (targetHostname === domain || targetHostname.endsWith('.' + domain)) {
      return target;
    } else {
      // Return the fallback domain URL with https protocol
      return `https://${domain}`;
    }
  } catch (error) {
    // If URL parsing fails, return the fallback domain URL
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
