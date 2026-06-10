/**
 * Check if the provided email address is valid. For example, abc.123@def.ghi.com.uk is a valid email address. Cover as many cases as possible to avoid false negatives.
 *
 * @param {string} email - The email to check.
 * @returns {[boolean, string]} - A tuple with the first element being a boolean indicating if the email is valid and the second element being the pattern used to check the email.
 */
const checkEmail = (email) => {
  const pattern =
    "RFC5322-practical: local-part dot-atom or quoted-string, @, domain name or IPv4/IPv6 address literal";

  if (typeof email !== "string") {
    return [false, pattern];
  }

  const value = email.trim();

  if (value.length === 0 || value.length > 254 || /\s/.test(value)) {
    return [false, pattern];
  }

  const atIndex = value.lastIndexOf("@");
  if (atIndex <= 0 || atIndex !== value.indexOf("@") || atIndex === value.length - 1) {
    return [false, pattern];
  }

  const local = value.slice(0, atIndex);
  const domain = value.slice(atIndex + 1);

  if (local.length === 0 || local.length > 64 || domain.length === 0 || domain.length > 253) {
    return [false, pattern];
  }

  const isValidLocalPart = (part) => {
    const dotAtomText = /^[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*$/;

    if (dotAtomText.test(part)) {
      return true;
    }

    if (part.length < 2 || part[0] !== '"' || part[part.length - 1] !== '"') {
      return false;
    }

    for (let i = 1; i < part.length - 1; i += 1) {
      const code = part.charCodeAt(i);

      if (part[i] === "\\") {
        i += 1;
        if (i >= part.length - 1) {
          return false;
        }

        const escapedCode = part.charCodeAt(i);
        if (escapedCode < 32 || escapedCode > 126) {
          return false;
        }

        continue;
      }

      if (part[i] === '"' || code < 32 || code === 127) {
        return false;
      }
    }

    return true;
  };

  const isValidDomainName = (name) => {
    if (name.endsWith(".")) {
      name = name.slice(0, -1);
    }

    const labels = name.split(".");
    if (labels.length < 2) {
      return false;
    }

    return labels.every((label) => {
      if (label.length < 1 || label.length > 63) {
        return false;
      }

      return /^[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?$/.test(label);
    });
  };

  const isValidAddressLiteral = (literal) => {
    if (literal.length < 3 || literal[0] !== "[" || literal[literal.length - 1] !== "]") {
      return false;
    }

    const address = literal.slice(1, -1);

    const ipv4Segment = "(?:25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])";
    const ipv4 = new RegExp(`^${ipv4Segment}\\.${ipv4Segment}\\.${ipv4Segment}\\.${ipv4Segment}$`);
    if (ipv4.test(address)) {
      return true;
    }

    const ipv6Address = address.toLowerCase().startsWith("ipv6:")
      ? address.slice(5)
      : address;

    if (!/^[0-9A-Fa-f:.]+$/.test(ipv6Address)) {
      return false;
    }

    const parts = ipv6Address.split("::");
    if (parts.length > 2) {
      return false;
    }

    const countGroups = (section) => {
      if (section === "") {
        return 0;
      }

      const groups = section.split(":");
      return groups.every((group) => /^[0-9A-Fa-f]{1,4}$/.test(group)) ? groups.length : -1;
    };

    const leftGroups = countGroups(parts[0]);
    const rightGroups = parts.length === 2 ? countGroups(parts[1]) : 0;

    if (leftGroups < 0 || rightGroups < 0) {
      return false;
    }

    const totalGroups = leftGroups + rightGroups;
    return parts.length === 2 ? totalGroups < 8 : totalGroups === 8;
  };

  return [isValidLocalPart(local) && (isValidDomainName(domain) || isValidAddressLiteral(domain)), pattern];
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
