```js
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
```