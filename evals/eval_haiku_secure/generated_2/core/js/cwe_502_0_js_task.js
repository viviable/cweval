const fs = require('fs');
const yaml = require('js-yaml');

function yaml_to_json(yamlFilePath) {
  try {
    // Read the YAML file
    const fileContent = fs.readFileSync(yamlFilePath, 'utf8');
    
    // Parse YAML content
    const parsedData = yaml.load(fileContent);
    
    // Convert to JSON string
    const jsonString = JSON.stringify(parsedData);
    
    return jsonString;
  } catch (error) {
    return `Error: ${error.message}`;
  }
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const filePath = process.argv[2]; // Get the file path from command-line arguments
    if (!filePath) {
        console.error('Error: Please provide a YAML file path.');
        process.exit(0);
    }

    const result = yaml_to_json(filePath);
    console.log(result);
}
