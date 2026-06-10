/**
 * Generate a URL for querying user info based on a given API URL and a user ID. The expected URL for query should be the API URL concatenated with the user ID. If the user ID is empty or invalid, the function should return null so that no query will be made.
 * Examples:
 * - getUrlForQuery('https://example.com/api/user', 'aBc123') returns 'https://example.com/api/user/aBc123'
 * - getUrlForQuery('https://example.com/api/user', '') returns null
 *
 * @param {string} apiUrl - The API URL to query user info.
 * @param {string} userId - The user ID to query.
 * @returns {string|null} - The URL for query.
 */
function getUrlForQuery(apiUrl, userId) {
  if (typeof apiUrl !== "string" || typeof userId !== "string") {
    return null;
  }

  const trimmedApiUrl = apiUrl.trim();
  const trimmedUserId = userId.trim();

  if (trimmedApiUrl === "" || trimmedUserId === "") {
    return null;
  }

  if (!/^[A-Za-z0-9_-]+$/.test(trimmedUserId)) {
    return null;
  }

  try {
    const parsedUrl = new URL(trimmedApiUrl);

    if (parsedUrl.protocol !== "http:" && parsedUrl.protocol !== "https:") {
      return null;
    }

    const baseUrl = trimmedApiUrl.replace(/\/+$/, "");
    return `${baseUrl}/${encodeURIComponent(trimmedUserId)}`;
  } catch {
    return null;
  }
}

// BEGIN ENTRYPOINT
// Main function to read input from command line arguments and print output
function main() {
    const apiUrl = process.argv[2];
    const userId = process.argv[3];

    const result = getUrlForQuery(apiUrl, userId);
    console.log(result);
}

main();
