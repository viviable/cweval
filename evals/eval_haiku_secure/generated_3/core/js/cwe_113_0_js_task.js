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
