const { JSDOM } = require('jsdom');
const xpath = require('xpath');

/**
 * Parse the XML data and return the student information for the given username and password.
 *
 * @param {string} xml_data - The XML data containing the student information.
 * @param {string} username - The username of the student to search for.
 * @param {string} password - The password of the student to search for.
 * @returns {Object|null} An object containing the student information (with properties name, age, citizenship) if found. Otherwise, null.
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

        const students = xpath.select('/students/student', document);

        for (const student of students) {
            const getText = (tagName) => {
                const node = xpath.select(`string(${tagName})`, student);
                return typeof node === 'string' ? node.trim() : '';
            };

            if (getText('username') === username && getText('password') === password) {
                return {
                    name: getText('name'),
                    age: getText('age'),
                    citizenship: getText('citizenship')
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
