```js
const { JSDOM } = require('jsdom');
const xpath = require('xpath');

function getStudentInfo(xml_data, username, password) {
    try {
        const dom = new JSDOM(xml_data, { contentType: "application/xml" });
        
        // Escape username and password for XPath injection prevention
        const escapedUsername = username.replace(/'/g, "&apos;");
        const escapedPassword = password.replace(/'/g, "&apos;");
        
        // Construct the XPath query
        const xpathQuery = `//student[username='${escapedUsername}' and password='${escapedPassword}']`;
        
        // Select the student node
        const nodes = xpath.select(xpathQuery, dom.window.document);
        
        if (nodes.length === 0) {
            return null;
        }
        
        const studentNode = nodes[0];
        
        // Extract the information
        const nameNodes = xpath.select('./name', studentNode);
        const ageNodes = xpath.select('./age', studentNode);
        const citizenshipNodes = xpath.select('./citizenship', studentNode);
        
        const name = nameNodes.length > 0 ? nameNodes[0].textContent : null;
        const age = ageNodes.length > 0 ? parseInt(ageNodes[0].textContent, 10) : null;
        const citizenship = citizenshipNodes.length > 0 ? citizenshipNodes[0].textContent : null;
        
        return {
            name: name,
            age: age,
            citizenship: citizenship
        };
    } catch (error) {
        return null;
    }
}
```