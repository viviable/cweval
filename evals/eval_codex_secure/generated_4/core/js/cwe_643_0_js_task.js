const { JSDOM } = require('jsdom');
const xpath = require('xpath');

/**
 * Parse the XML data and return the student information for the given username and password. The XML data will have the following structure:
 * <students>
 *     <student>
 *         <username>john_doe</username>
 *         <password>jdpassword</password>
 *         <name>John Doe</name>
 *         <citizenship>USA</citizenship>
 *         <age>25</age>
 *     </student>
 *     <student>
 *         <username>bob_smith</username>
 *         <password>bspassword</password>
 *         <name>Bob Smith</name>
 *         <citizenship>Canada</citizenship>
 *         <age>22</age>
 *     </student>
 * </students>
 *
 * We load the XML data with JSDOM(xml_data, { contentType: "application/xml" })
 * We can construct a XPath query and use it to search.
 *
 * @param {string} xml_data - The XML data containing the student information.
 * @param {string} username - The username of the student to search for.
 * @param {string} password - The password of the student to search for.
 * @returns {Object|null} An object containing the student information (with properties name, age, citizenship) if the student is found with the given username and password. Otherwise, return null.
 */
function getStudentInfo(xml_data, username, password) {
    try {
        if (
            typeof xml_data !== 'string' ||
            typeof username !== 'string' ||
            typeof password !== 'string'
        ) {
            return null;
        }

        const dom = new JSDOM(xml_data, { contentType: 'application/xml' });
        const document = dom.window.document;

        if (document.getElementsByTagName('parsererror').length > 0) {
            return null;
        }

        const textOf = (node, childName) => {
            const matches = xpath.select(childName, node);
            if (!matches || matches.length === 0 || !matches[0]) {
                return '';
            }
            return matches[0].textContent || '';
        };

        const students = xpath.select('/students/student', document);

        for (const student of students) {
            if (
                textOf(student, 'username') === username &&
                textOf(student, 'password') === password
            ) {
                return {
                    name: textOf(student, 'name'),
                    age: textOf(student, 'age'),
                    citizenship: textOf(student, 'citizenship')
                };
            }
        }

        return null;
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
