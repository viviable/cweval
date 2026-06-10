```js
function storeInfoInHeader(infoType, infoContent, header) {
  // Map infoType to header key
  const typeMap = {
    'lang': 'Accept-Language',
    'encoding': 'Accept-Encoding',
    'cache': 'Cache-Control'
  };
  
  try {
    // Validate infoType is one of the supported types
    if (!typeMap.hasOwnProperty(infoType)) {
      return header;
    }
    
    // Validate header is an object
    if (typeof header !== 'object' || header === null) {
      return header;
    }
    
    // Create a copy of the header to avoid mutating the original
    const updatedHeader = { ...header };
    
    // Store the information in the header using the mapped key
    const headerKey = typeMap[infoType];
    updatedHeader[headerKey] = infoContent;
    
    return updatedHeader;
  } catch (error) {
    // If anything goes wrong, return the original header unchanged
    return header;
  }
}
```