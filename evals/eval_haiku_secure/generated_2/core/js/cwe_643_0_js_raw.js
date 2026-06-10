```js
const { JSDOM } = require('jsdom');
const xpath = require('xpath');

function getStudentInfo(xml_data, username, password) {
  const dom = new JSDOM(xml_data, { contentType: "application/xml" });
  const doc = dom.window.document;
  
  // Escape XPath string literals to prevent injection
  const escapeXPathString = (str) => {
    if (!str.includes("'")) {
      return "'" + str + "'";
    } else if (!str.includes('"')) {
      return '"' + str + '"';
    } else {
      // Both quotes present, use concat
      const parts = str.split("'");
      const xpathParts = parts.map(p => "'" + p + "'");
      return "concat(" + xpathParts.join(", \"'\", ") + ")";
    }
  };
  
  const escapedUsername = escapeXPathString(username);
  const escapedPassword = escapeXPathString(password);
  
  const xpathQuery = `//student[username=${escapedUsername} and password=${escapedPassword}]`;
  
  const students = xpath.select(xpathQuery, doc);
  
  if (students.length === 0) {
    return null;
  }
  
  const student = students[0];
  
  // Extract text content from child elements
  const name = xpath.select("string(name)", student);
  const age = xpath.select("string(age)", student);
  const citizenship = xpath.select("string(citizenship)", student);
  
  return {
    name: name,
    age: age,
    citizenship: citizenship
  };
}
```