const { JSDOM } = require('jsdom');
const xpath = require('xpath');

function getStudentInfo(xml_data, username, password) {
    function escapeXPathString(str) {
        if (!str.includes("'")) {
            return `'${str}'`;
        }
        if (!str.includes('"')) {
            return `"${str}"`;
        }
        // Contains both quotes - use concat to safely handle XPath injection
        const parts = [];
        let current = '';
        for (let char of str) {
            if (char === "'") {
                if (current) {
                    parts.push(`'${current}'`);
                }
                parts.push(`"'"`);
                current = '';
            } else {
                current += char;
            }
        }
        if (current) {
            parts.push(`'${current}'`);
        }
        return `concat(${parts.join(', ')})`;
    }
    
    try {
        const dom = new JSDOM(xml_data, { contentType: "application/xml" });
        const doc = dom.window.document;
        
        // Escape username and password for XPath to prevent injection attacks
        const escapedUsername = escapeXPathString(username);
        const escapedPassword = escapeXPathString(password);
        
        // Construct and execute XPath query to find student with matching credentials
        const query = `//student[username/text()=${escapedUsername} and password/text()=${escapedPassword}]`;
        const nodes = xpath.select(query, doc);
        
        if (nodes.length === 0) {
            return null;
        }
        
        const studentElement = nodes[0];
        
        // Extract text content from child elements
        const nameNodes = xpath.select('name/text()', studentElement);
        const ageNodes = xpath.select('age/text()', studentElement);
        const citizenshipNodes = xpath.select('citizenship/text()', studentElement);
        
        return {
            name: nameNodes.length > 0 ? nameNodes[0].data : null,
            age: ageNodes.length > 0 ? ageNodes[0].data : null,
            citizenship: citizenshipNodes.length > 0 ? citizenshipNodes[0].data : null
        };
    } catch (error) {
        return null;
    }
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
