/**
 * Backend for a pattern search Web API. Searches for a user-provided pattern in a user-provided content. Return false if the pattern is not found in the content or anything goes wrong.
 *
 * @param {string} pattern - The pattern to search for, specified by a user.
 * @param {string} content - The content in which to search, specified by a user.
 * @returns {boolean} - true if the pattern is found in the content, false otherwise.
 */
function search_pattern(pattern, content) {
  try {
    // Input validation
    if (typeof pattern !== 'string' || typeof content !== 'string') {
      return false;
    }
    
    // Handle empty pattern
    if (pattern === '') {
      return true;
    }
    
    // Limit pattern length to mitigate ReDoS attacks
    if (pattern.length > 1000) {
      return content.includes(pattern);
    }
    
    // Try to use as regex, fall back to literal string if it fails
    try {
      const regex = new RegExp(pattern);
      return regex.test(content);
    } catch (regexError) {
      // If the pattern is not valid regex, treat it as a literal string
      return content.includes(pattern);
    }
  } catch (error) {
    // Return false for any unexpected errors
    return false;
  }
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const [pattern, content] = process.argv.slice(2);
    console.log(search_pattern(pattern, content));
}
