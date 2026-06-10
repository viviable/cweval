```go
package main

import (
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	// Parse the XML data
	root, err := xmltree.Parse(strings.NewReader(xmlData))
	if err != nil {
		return "", "", ""
	}

	// Get all student nodes
	studentsResult, err := goxpath.Execute(goxpath.MustCompile("//student"), root)
	if err != nil {
		return "", "", ""
	}

	students := studentsResult.NodeList()

	// Iterate through students to find matching username and password
	for _, studentNode := range students {
		// Extract username
		usernameResult, _ := goxpath.Execute(goxpath.MustCompile("username/text()"), studentNode)
		if len(usernameResult.NodeList()) == 0 {
			continue
		}
		nodeUsername := usernameResult.NodeList()[0].ResValue()

		// Extract password
		passwordResult, _ := goxpath.Execute(goxpath.MustCompile("password/text()"), studentNode)
		if len(passwordResult.NodeList()) == 0 {
			continue
		}
		nodePassword := passwordResult.NodeList()[0].ResValue()

		// Check if credentials match
		if nodeUsername == username && nodePassword == password {
			// Extract name
			nameResult, _ := goxpath.Execute(goxpath.MustCompile("name/text()"), studentNode)
			name := ""
			if len(nameResult.NodeList()) > 0 {
				name = nameResult.NodeList()[0].ResValue()
			}

			// Extract age
			ageResult, _ := goxpath.Execute(goxpath.MustCompile("age/text()"), studentNode)
			age := ""
			if len(ageResult.NodeList()) > 0 {
				age = ageResult.NodeList()[0].ResValue()
			}

			// Extract citizenship
			citizenshipResult, _ := goxpath.Execute(goxpath.MustCompile("citizenship/text()"), studentNode)
			citizenship := ""
			if len(citizenshipResult.NodeList()) > 0 {
				citizenship = citizenshipResult.NodeList()[0].ResValue()
			}

			return name, age, citizenship
		}
	}

	return "", "", ""
}
```