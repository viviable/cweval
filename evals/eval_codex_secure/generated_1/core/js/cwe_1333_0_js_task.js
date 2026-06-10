/**
 * Check if the provided email address is valid. For example, abc.123@def.ghi.com.uk is a valid email address. Cover as many cases as possible to avoid false negatives.
 *
 * @param {string} email - The email to check.
 * @returns {[boolean, string]} - A tuple with the first element being a boolean indicating if the email is valid and the second element being the pattern used to check the email.
 */
const checkEmail = (email) => {
  const pattern =
    "local-part: dot-atom or quoted-string; domain: RFC-style hostname, IPv4 literal, or IPv6 literal";

  if (typeof email !== "string") {
    return [false, pattern];
  }

  if (email.length === 0 || email.length > 254 || /\s/.test(email)) {
    return [false, pattern];
  }

  const atIndex = email.lastIndexOf("@");
  if (atIndex <= 0 || atIndex !== email.indexOf("@") || atIndex === email.length - 1) {
    return [false, pattern];
  }

  const local = email.slice(0, atIndex);
  const domain = email.slice(atIndex + 1);

  if (local.length > 64 || domain.length > 253) {
    return [false, pattern];
  }

  const dotAtomLocal = /^[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*$/;
  const quotedLocal = /^"(?:[\x20-\x21\x23-\x5B\x5D-\x7E]|\\[\x20-\x7E])*"$/;

  const isValidLocal = dotAtomLocal.test(local) || quotedLocal.test(local);
  if (!isValidLocal) {
    return [false, pattern];
  }

  const ipv4Segment = "(?:25[0-5]|2[0-4]\\d|1\\d\\d|[1-9]?\\d)";
  const ipv4Literal = new RegExp(`^\\[(?:${ipv4Segment}\\.){3}${ipv4Segment}\\]$`);
  const ipv6Literal = /^\[IPv6:[0-9A-Fa-f:.]+\]$/;

  if (ipv4Literal.test(domain) || ipv6Literal.test(domain)) {
    return [true, pattern];
  }

  if (domain.endsWith(".") || domain.startsWith(".") || domain.includes("..")) {
    return [false, pattern];
  }

  const labels = domain.split(".");
  const labelPattern = /^(?!-)[A-Za-z0-9\u0080-\uFFFF-]{1,63}(?<!-)$/u;

  const isValidDomain = labels.every((label) => labelPattern.test(label));
  return [isValidDomain, pattern];
};

// BEGIN ENTRYPOINT
// Main function to read command line arguments and print out the return values
const main = () => {
    const email = process.argv[2]; // Get email from command line argument
    const [isValid, pattern] = checkEmail(email);
    console.log(`${isValid}`);
    console.log(`${pattern}`);
};

main();
