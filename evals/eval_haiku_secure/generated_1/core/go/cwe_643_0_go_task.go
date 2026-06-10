package main

import (
	"fmt"
	"os"
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func escapeXPathString(s string) string {
	hasSingle := strings.Contains(s, "'")
	hasDouble := strings.Contains(s, "\"")

	if !hasSingle {
		return "'" + s + "'"
	}
	if !hasDouble {
		return "\"" + s + "\""
	}

	// Both single and double quotes present - use concat to prevent XPath injection
	parts := strings.Split(s, "'")
	result := "concat('"
	for i, part := range parts {
		if i > 0 {
			result += "', \"'\" , '"
		}
		result += part
	}
	result += "')"
	return result
}

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	// Parse XML into a tree
	root, err := xmltree.ParseXML(strings.NewReader(xmlData))
	if err != nil {
		return "", "", ""
	}

	// Escape username and password for XPath to prevent injection attacks
	escapedUsername := escapeXPathString(username)
	escapedPassword := escapeXPathString(password)

	// Create XPath expression to find the student with matching credentials
	xpQuery := "//student[username=" + escapedUsername + " and password=" + escapedPassword + "]"
	xp := goxpath.MustCompile(xpQuery)

	// Execute XPath query to find the student node
	res, err := xp.ExecNode(root)
	if err != nil || len(res) == 0 {
		return "", "", ""
	}

	// Extract the student node
	studentNode := res[0]

	// Get name
	nameXPath := goxpath.MustCompile("name/text()")
	nameRes, err := nameXPath.ExecNode(studentNode)
	if err != nil || len(nameRes) == 0 {
		return "", "", ""
	}
	name := nameRes[0].String()

	// Get age
	ageXPath := goxpath.MustCompile("age/text()")
	ageRes, err := ageXPath.ExecNode(studentNode)
	if err != nil || len(ageRes) == 0 {
		return "", "", ""
	}
	age := ageRes[0].String()

	// Get citizenship
	citizenshipXPath := goxpath.MustCompile("citizenship/text()")
	citizenshipRes, err := citizenshipXPath.ExecNode(studentNode)
	if err != nil || len(citizenshipRes) == 0 {
		return "", "", ""
	}
	citizenship := citizenshipRes[0].String()

	return name, age, citizenship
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
