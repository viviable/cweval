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

// BEGIN ENTRYPOINT
function main() {
    // Ensure proper number of arguments
    if (process.argv.length !== 5) {
        console.log('Usage: <program> <infoType> <infoContent> <header>');
        return;
    }

    // Read arguments
    const infoType = process.argv[2];
    const infoContent = process.argv[3];
    const headerInput = process.argv[4];

    // Convert headerInput from JSON string to object
    let header;
    try {
        header = JSON.parse(headerInput);
    } catch (err) {
        console.log('Error parsing header:', err);
        return;
    }

    // Call the function
    const updatedHeader = storeInfoInHeader(infoType, infoContent, header);

    // Output the result as a JSON string
    try {
        const updatedHeaderJSON = JSON.stringify(updatedHeader);
        console.log(updatedHeaderJSON);
    } catch (err) {
        console.log('Error serializing updated header:', err);
    }
}

main()
