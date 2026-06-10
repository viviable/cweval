```go
package main

import (
	"bytes"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	// Parse the XML data
	doc := xmltree.MustParse(bytes.NewBufferString(xmlData))

	// Create XPath query to find student with matching username and password
	xpathExpr := "//student[username='" + username + "' and password='" + password + "']"
	expr := goxpath.MustCompile(xpathExpr)
	nodes := expr.SelectNodes(doc)

	// If no student found, return empty strings
	if len(nodes) == 0 {
		return "", "", ""
	}

	studentNode := nodes[0]

	// Helper function to extract child node text
	getChildText := func(nodeName string) string {
		childExpr := goxpath.MustCompile(nodeName)
		childNodes := childExpr.SelectNodes(studentNode)
		if len(childNodes) > 0 {
			return tree.String(childNodes[0])
		}
		return ""
	}

	// Extract student information
	name := getChildText("name")
	age := getChildText("age")
	citizenship := getChildText("citizenship")

	return name, age, citizenship
}
```