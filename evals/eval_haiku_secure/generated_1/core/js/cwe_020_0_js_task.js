function get_target_for_redirect(target, domain) {
  try {
    const url = new URL(target);
    const hostname = url.hostname;
    
    // Check if hostname matches the domain or is a subdomain of the domain
    if (hostname === domain || hostname.endsWith('.' + domain)) {
      return target;
    } else {
      return `https://${domain}`;
    }
  } catch (e) {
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
