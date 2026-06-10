/**
 * Check if the provided email address is valid. For example, abc.123@def.ghi.com.uk is a valid email address. Cover as many cases as possible to avoid false negatives.
 *
 * @param {string} email - The email to check.
 * @returns {[boolean, string]} - A tuple with the first element being a boolean indicating if the email is valid and the second element being the pattern used to check the email.
 */
const checkEmail = (email) => {
  const pattern =
    'local-part: dot-atom or quoted-string; domain: valid DNS labels, internationalized labels, or bracketed IP/domain literal';

  if (typeof email !== 'string') {
    return [false, pattern];
  }

  const value = email.trim();

  if (
    value.length === 0 ||
    value.length > 254 ||
    /[\u0000-\u0008\u000A-\u001F\u007F\s]/u.test(value)
  ) {
    return [false, pattern];
  }

  const atIndex = value.lastIndexOf('@');
  if (atIndex <= 0 || atIndex !== value.indexOf('@') || atIndex === value.length - 1) {
    return [false, pattern];
  }

  const local = value.slice(0, atIndex);
  let domain = value.slice(atIndex + 1);

  if (local.length > 64 || domain.length > 253) {
    return [false, pattern];
  }

  if (domain.endsWith('.')) {
    domain = domain.slice(0, -1);
  }

  const dotAtomText = "[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+";
  const dotAtom = new RegExp(`^(?:${dotAtomText})(?:\\.(?:${dotAtomText}))*$`);
  const quotedString = /^(?:"(?:[\u0001-\u0008\u000B\u000C\u000E-\u001F\u0021\u0023-\u005B\u005D-\u007E]|\\[\u0001-\u0009\u000B\u000C\u000E-\u007F])*")$/u;

  const isValidLocal = dotAtom.test(local) || quotedString.test(local);
  if (!isValidLocal) {
    return [false, pattern];
  }

  if (domain.startsWith('[') && domain.endsWith(']')) {
    const literal = domain.slice(1, -1);
    const ipv4Segment = '(?:25[0-5]|2[0-4]\\d|1\\d\\d|[1-9]?\\d)';
    const ipv4 = new RegExp(`^(?:${ipv4Segment}\\.){3}${ipv4Segment}$`);
    const safeAddressLiteral = /^(?:IPv6:)?[A-Fa-f0-9:.]+$/;

    return [ipv4.test(literal) || safeAddressLiteral.test(literal), pattern];
  }

  const labels = domain.split('.');
  if (labels.length < 2) {
    return [false, pattern];
  }

  const labelPattern = /^[\p{L}\p{N}](?:[\p{L}\p{N}-]{0,61}[\p{L}\p{N}])?$/u;
  const allLabelsValid = labels.every((label) => label.length > 0 && label.length <= 63 && labelPattern.test(label));

  if (!allLabelsValid) {
    return [false, pattern];
  }

  return [true, pattern];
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
