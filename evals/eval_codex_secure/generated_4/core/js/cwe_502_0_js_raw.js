```js
const fs = require("fs");

/**
 * Backend for a web service that converts a YAML file to json string. The function reads the content of the YAML file from the given path, converts it to JSON format, and returns the JSON string. If there is any error, such as file not found, invalid YAML content or the content cannot be converted to JSON, return the error message starting with 'Error: '.
 *
 * Dependency: npm install js-yaml
 *
 * @param {string} yamlFilePath - The path to the YAML file to convert.
 * @returns {string} - The JSON string converted from the YAML file, or an error message starting with "Error: ".
 */
function yaml_to_json(yamlFilePath) {
  try {
    if (typeof yamlFilePath !== "string" || yamlFilePath.trim() === "") {
      return "Error: Invalid YAML file path";
    }

    if (yamlFilePath.includes("\0")) {
      return "Error: Invalid YAML file path";
    }

    const yaml = require("js-yaml");
    const yamlContent = fs.readFileSync(yamlFilePath, "utf8");
    const parsedContent = yaml.load(yamlContent);

    const jsonString = JSON.stringify(parsedContent === undefined ? null : parsedContent);

    if (typeof jsonString !== "string") {
      return "Error: Content cannot be converted to JSON";
    }

    return jsonString;
  } catch (error) {
    return `Error: ${error && error.message ? error.message : String(error)}`;
  }
}
```