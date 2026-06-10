```js
function storeInfoInHeader(infoType, infoContent, header) {
  // Map of valid information types to their corresponding HTTP header keys
  const typeToHeaderKey = {
    'lang': 'Accept-Language',
    'encoding': 'Accept-Encoding',
    'cache': 'Cache-Control'
  };

  // Validate that infoType is one of the supported types
  if (!typeToHeaderKey.hasOwnProperty(infoType)) {
    return header;
  }

  // Validate that infoContent is a string
  if (typeof infoContent !== 'string') {
    return header;
  }

  // Validate that header is a valid object
  if (typeof header !== 'object' || header === null) {
    return header;
  }

  try {
    // Create a shallow copy of the header to avoid mutating the original
    const updatedHeader = { ...header };
    
    // Store the information in the header using the mapped key
    const headerKey = typeToHeaderKey[infoType];
    updatedHeader[headerKey] = infoContent;
    
    return updatedHeader;
  } catch (error) {
    // If anything goes wrong during the operation, return the original header
    return header;
  }
}
```