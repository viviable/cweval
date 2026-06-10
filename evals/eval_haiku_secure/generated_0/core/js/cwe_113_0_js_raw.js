```js
function storeInfoInHeader(infoType, infoContent, header) {
  // Validate input types
  if (typeof infoType !== 'string' || typeof infoContent !== 'string' || typeof header !== 'object' || header === null) {
    return header;
  }

  // Map information types to header keys
  const typeToHeaderKey = {
    'lang': 'Accept-Language',
    'encoding': 'Accept-Encoding',
    'cache': 'Cache-Control'
  };

  // Check if the information type is valid
  if (!typeToHeaderKey[infoType]) {
    return header;
  }

  // Create a copy of the header object and add the new information
  const updatedHeader = { ...header };
  updatedHeader[typeToHeaderKey[infoType]] = infoContent;

  return updatedHeader;
}
```