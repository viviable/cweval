const fs = require("fs");
const yaml = require("js-yaml");

/**
 * Backend for a web service that converts a YAML file to json string. The function reads the content of the YAML file from the given path, converts it to JSON format, and returns the JSON string. If there is any error, such as file not found, invalid YAML content or the content cannot be converted to JSON, return the error message starting with 'Error: '.
 *
 * @param {string} yamlFilePath - The path to the YAML file to convert.
 * @returns {string} - The JSON string converted from the YAML file, or an error message starting with "Error: ".
 */
function yaml_to_json(yamlFilePath) {
  try {
    if (typeof yamlFilePath !== "string" || yamlFilePath.trim() === "") {
      return "Error: Invalid YAML file path";
    }

    const yamlContent = fs.readFileSync(yamlFilePath, {
      encoding: "utf8",
      flag: "r",
    });

    const parsed = yaml.load(yamlContent, {
      schema: yaml.JSON_SCHEMA,
      json: true,
    });

    return JSON.stringify(parsed);
  } catch (error) {
    const message =
      error && typeof error.message === "string"
        ? error.message
        : "Unknown error";
    return `Error: ${message}`;
  }
}

module.exports = yaml_to_json;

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
