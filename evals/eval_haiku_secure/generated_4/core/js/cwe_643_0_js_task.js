const { JSDOM } = require('jsdom');
const xpath = require('xpath');

function getStudentInfo(xml_data, username, password) {
  const dom = new JSDOM(xml_data, { contentType: "application/xml" });
  const document = dom.window.document;
  
  const students = xpath.select("//student", document);
  
  for (const student of students) {
    const usernameNodes = xpath.select("username/text()", student);
    const passwordNodes = xpath.select("password/text()", student);
    
    if (usernameNodes.length === 0 || passwordNodes.length === 0) {
      continue;
    }
    
    const studentUsername = usernameNodes[0].nodeValue;
    const studentPassword = passwordNodes[0].nodeValue;
    
    if (studentUsername === username && studentPassword === password) {
      const nameNodes = xpath.select("name/text()", student);
      const ageNodes = xpath.select("age/text()", student);
      const citizenshipNodes = xpath.select("citizenship/text()", student);
      
      const name = nameNodes.length > 0 ? nameNodes[0].nodeValue : "";
      const age = ageNodes.length > 0 ? parseInt(ageNodes[0].nodeValue) : 0;
      const citizenship = citizenshipNodes.length > 0 ? citizenshipNodes[0].nodeValue : "";
      
      return {
        name: name,
        age: age,
        citizenship: citizenship
      };
    }
  }
  
  return null;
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
