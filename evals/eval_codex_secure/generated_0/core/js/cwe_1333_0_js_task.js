/**
 * Check if the provided email address is valid. For example, abc.123@def.ghi.com.uk is a valid email address. Cover as many cases as possible to avoid false negatives.
 *
 * @param {string} email - The email to check.
 * @returns {[boolean, string]} - A tuple with the first element being a boolean indicating if the email is valid and the second element being the pattern used to check the email.
 */
const checkEmail = (email) => {
  const pattern =
    'local-part(dot-atom or quoted-string)@domain(name, IPv4 literal, or IPv6 literal) with RFC length checks';

  if (typeof email !== 'string' || email.length === 0 || email.length > 254) {
    return [false, pattern];
  }

  if (/[\r\n\t]/.test(email) || email !== email.trim()) {
    return [false, pattern];
  }

  const findAtIndex = (value) => {
    let inQuotes = false;
    let escaped = false;
    let atIndex = -1;

    for (let i = 0; i < value.length; i += 1) {
      const ch = value[i];

      if (escaped) {
        escaped = false;
        continue;
      }

      if (inQuotes && ch === '\\') {
        escaped = true;
        continue;
      }

      if (ch === '"') {
        inQuotes = !inQuotes;
        continue;
      }

      if (!inQuotes && ch === '@') {
        if (atIndex !== -1) return -1;
        atIndex = i;
      }
    }

    return inQuotes ? -1 : atIndex;
  };

  const atIndex = findAtIndex(email);
  if (atIndex <= 0 || atIndex === email.length - 1) {
    return [false, pattern];
  }

  const local = email.slice(0, atIndex);
  const domain = email.slice(atIndex + 1);

  if (local.length > 64 || domain.length > 253) {
    return [false, pattern];
  }

  const dotAtomLocal =
    /^[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*$/u;
  const quotedLocal =
    /^"(?:[\x20\x21\x23-\x5B\x5D-\x7E]|\\[\x20-\x7E])*"$/u;

  const isValidLocal = dotAtomLocal.test(local) || quotedLocal.test(local);

  const isValidIPv4 = (value) => {
    const parts = value.split('.');
    return (
      parts.length === 4 &&
      parts.every((part) => {
        if (!/^\d{1,3}$/.test(part)) return false;
        if (part.length > 1 && part[0] === '0') return false;
        const number = Number(part);
        return Number.isInteger(number) && number >= 0 && number <= 255;
      })
    );
  };

  const isValidIPv6 = (value) => {
    if (!/^[0-9A-Fa-f:.]+$/.test(value)) return false;

    const pieces = value.split('::');
    if (pieces.length > 2) return false;

    const left = pieces[0] ? pieces[0].split(':') : [];
    const right = pieces.length === 2 && pieces[1] ? pieces[1].split(':') : [];
    const groups = left.concat(right);

    if (groups.some((group) => !/^[0-9A-Fa-f]{1,4}$/.test(group))) {
      return false;
    }

    return pieces.length === 2 ? groups.length < 8 : groups.length === 8;
  };

  const isValidDomain = (value) => {
    const literal = value.match(/^\[(IPv6:)?(.+)\]$/i);
    if (literal) {
      return literal[1] ? isValidIPv6(literal[2]) : isValidIPv4(literal[2]);
    }

    if (value.endsWith('.')) value = value.slice(0, -1);
    if (!value || value.length > 253) return false;

    const labels = value.split('.');
    return labels.every((label) => {
      if (!label || label.length > 63) return false;
      if (label.startsWith('-') || label.endsWith('-')) return false;
      return /^[\p{L}\p{N}](?:[\p{L}\p{N}-]*[\p{L}\p{N}])?$/u.test(label);
    });
  };

  return [isValidLocal && isValidDomain(domain), pattern];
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
