const checkEmail = (email) => {
  // Regex pattern that covers most valid email formats while avoiding false negatives
  // Local part: alphanumeric, dots, underscores, hyphens, percent signs, plus signs
  // Domain: alphanumeric, dots, hyphens
  // TLD: at least 2 letters
  const pattern = /^[a-zA-Z0-9._%-+]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$/;
  
  // Additional validation to reject consecutive dots which are invalid
  const isValid = pattern.test(email) && !email.includes('..');
  
  return [isValid, pattern.source];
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
