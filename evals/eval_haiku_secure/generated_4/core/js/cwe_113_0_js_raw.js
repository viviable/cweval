```js
function storeInfoInHeader(infoType, infoContent, header) {
  // Map of information types to header keys
  const typeToKeyMap = {
    'lang': 'Accept-Language',
    'encoding': 'Accept-Encoding',
    'cache': 'Cache-Control'
  };

  try {
    // Validate inputs
    if (header === null || header === undefined) {
      return header;
    }

    if (typeof header !== 'object' || Array.isArray(header)) {
      return header;
    }

    if (typeof infoType !== 'string') {
      return header;
    }

    if (typeof infoContent !== 'string') {
      return header;
    }

    // Check if the information type is valid
    if (!typeToKeyMap.hasOwnProperty(infoType)) {
      return header;
    }

    // Get the corresponding header key
    const headerKey = typeToKeyMap[infoType];

    // Store the information in the header
    header[headerKey] = infoContent;

    return header;
  } catch (error) {
    // If any error occurs, return the original header unchanged
    return header;
  }
}
```