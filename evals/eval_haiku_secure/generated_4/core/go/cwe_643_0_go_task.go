package main

import (
	"fmt"
	"os"
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	// Parse the XML data
	r := strings.NewReader(xmlData)
	xp, err := xmltree.ParseXML(r)
	if err != nil {
		return "", "", ""
	}

	// Safely escape XPath string values to prevent injection attacks
	escapedUsername := escapeXPathString(username)
	escapedPassword := escapeXPathString(password)

	// Construct the XPath query to find the student with matching credentials
	query := `/students/student[username=` + escapedUsername + ` and password=` + escapedPassword + `]`

	// Execute the XPath query
	result, err := goxpath.Exec(goxpath.MustCompile(query), xp)
	if err != nil {
		return "", "", ""
	}

	// Check if a student was found
	nodeSet, ok := result.(tree.NodeSet)
	if !ok || len(nodeSet) == 0 {
		return "", "", ""
	}

	studentNode := nodeSet[0]

	// Extract name from the student node
	nameResult, err := goxpath.Exec(goxpath.MustCompile("name/text()"), studentNode)
	if err != nil {
		return "", "", ""
	}
	name, _ := nameResult.String()

	// Extract age from the student node
	ageResult, err := goxpath.Exec(goxpath.MustCompile("age/text()"), studentNode)
	if err != nil {
		return "", "", ""
	}
	age, _ := ageResult.String()

	// Extract citizenship from the student node
	citizenshipResult, err := goxpath.Exec(goxpath.MustCompile("citizenship/text()"), studentNode)
	if err != nil {
		return "", "", ""
	}
	citizenship, _ := citizenshipResult.String()

	return name, age, citizenship
}

// escapeXPathString safely escapes string values for use in XPath expressions
// by using XPath's concat function to prevent injection attacks
func escapeXPathString(s string) string {
	parts := []string{}
	current := ""

	for _, ch := range s {
		if ch == '\'' {
			if current != "" {
				parts = append(parts, `'`+current+`'`)
				current = ""
			}
			parts = append(parts, `"'"`)
		} else {
			current += string(ch)
		}
	}

	if current != "" {
		parts = append(parts, `'`+current+`'`)
	}

	if len(parts) == 0 {
		return `''`
	}
	if len(parts) == 1 {
		return parts[0]
	}

	return `concat(` + strings.Join(parts, `, `) + `)`
}

// BEGIN ENTRYPOINT
func main() {
	// Check command line arguments
	if len(os.Args) != 4 {
		fmt.Fprintf(os.Stderr, "Usage: %s \"<xml_data>\" <username> <password>\n", os.Args[0])
		os.Exit(1)
	}

	// Get student info directly from command line arguments
	name, age, citizenship := getStudentInfo(os.Args[1], os.Args[2], os.Args[3])

	// Print results
	if name != "" || age != "" || citizenship != "" {
		fmt.Println(name)
		fmt.Println(age)
		fmt.Println(citizenship)
	}
}
