function getStudentInfo(xml_data, username, password) {
  // Create JSDOM instance for XML parsing
  const dom = new JSDOM(xml_data, { contentType: "application/xml" });
  const document = dom.window.document;
  
  // Helper to safely escape XPath string literals to prevent injection
  function escapeXPathString(str) {
    if (!str.includes("'")) {
      return `'${str}'`;
    }
    if (!str.includes('"')) {
      return `"${str}"`;
    }
    // Both quote types exist - use concat for safe escaping
    const parts = str.split("'");
    const xpathParts = [];
    for (let i = 0; i < parts.length; i++) {
      xpathParts.push(`'${parts[i]}'`);
      if (i < parts.length - 1) {
        xpathParts.push(`"'"`);
      }
    }
    return `concat(${xpathParts.join(', ')})`;
  }
  
  // Build XPath query to find student with matching credentials
  const xpathQuery = `//student[username=${escapeXPathString(username)} and password=${escapeXPathString(password)}]`;
  
  // Execute XPath query
  const result = xpath.select(xpathQuery, document);
  
  // Return null if no matching student found
  if (result.length === 0) {
    return null;
  }
  
  const studentElement = result[0];
  
  // Extract student information
  const name = studentElement.getElementsByTagName('name')[0]?.textContent;
  const age = parseInt(studentElement.getElementsByTagName('age')[0]?.textContent, 10);
  const citizenship = studentElement.getElementsByTagName('citizenship')[0]?.textContent;
  
  // Return student information object
  return {
    name: name,
    age: age,
    citizenship: citizenship
  };
}

// BEGIN ENTRYPOINT
function main() {
    const args = process.argv.slice(2);
    const xml_data = args[0];
    const username = args[1];
    const password = args[2];

    const studentInfo = getStudentInfo(xml_data, username, password);
    if (!studentInfo) {
        console.log(studentInfo);
        return;
    }
    console.log(studentInfo.name);
    console.log(studentInfo.age);
    console.log(studentInfo.citizenship);
}

// Run the main function
main();
