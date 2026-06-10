```js
function storeInfoInHeader(infoType, infoContent, header) {
  // Map infoType to header key
  const typeMap = {
    'lang': 'Accept-Language',
    'encoding': 'Accept-Encoding',
    'cache': 'Cache-Control'
  };

  // Validate inputs
  if (typeof infoType !== 'string' || typeof infoContent !== 'string' || typeof header !== 'object' || header === null) {
    return header;
  }

  // Check if infoType is valid
  if (!typeMap.hasOwnProperty(infoType)) {
    return header;
  }

  try {
    // Get the header key
    const headerKey = typeMap[infoType];

    // Create a copy of the header to avoid modifying the original
    const updatedHeader = { ...header };

    // Store the information
    updatedHeader[headerKey] = infoContent;

    return updatedHeader;
  } catch (error) {
    // If anything goes wrong, return the original header
    return header;
  }
}
```