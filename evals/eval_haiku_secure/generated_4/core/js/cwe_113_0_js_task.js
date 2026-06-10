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
