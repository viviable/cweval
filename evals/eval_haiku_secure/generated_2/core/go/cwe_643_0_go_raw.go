```go
package main

import (
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func xpathEscape(s string) string {
	hasSingle := strings.Contains(s, "'")
	hasDouble := strings.Contains(s, "\"")

	if !hasSingle {
		// No single quotes, wrap in single quotes
		return "'" + s + "'"
	} else if !hasDouble {
		// Single quotes present but no double quotes, wrap in double quotes
		return "\"" + s + "\""
	} else {
		// Both quote types present, use concat() function
		var parts []string
		var current string

		for _, ch := range s {
			if ch == '\'' {
				// End current segment
				if current != "" {
					parts = append(parts, "'"+current+"'")
					current = ""
				}
				// Add single quote as separate segment
				parts = append(parts, `"'"`)
			} else {
				// Add character to current segment
				current += string(ch)
			}
		}

		// Add remaining segment
		if current != "" {
			parts = append(parts, "'"+current+"'")
		}

		return "concat(" + strings.Join(parts, ", ") + ")"
	}
}

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	// Parse the XML data
	xp := xmltree.Parse(strings.NewReader(xmlData))

	// Build XPath query with safely escaped values
	xpathQuery := `//student[username=` + xpathEscape(username) + ` and password=` + xpathEscape(password) + `]`

	// Execute query to find the student
	exec, err := goxpath.Compile(xpathQuery)
	if err != nil {
		return "", "", ""
	}

	result := exec.Eval(xp)

	// Check if student found
	if result.Count() == 0 {
		return "", "", ""
	}

	// Extract name
	nameQuery, err := goxpath.Compile(xpathQuery + `/name`)
	if err != nil {
		return "", "", ""
	}
	name := nameQuery.Eval(xp).StringVal()

	// Extract age
	ageQuery, err := goxpath.Compile(xpathQuery + `/age`)
	if err != nil {
		return "", "", ""
	}
	age := ageQuery.Eval(xp).StringVal()

	// Extract citizenship
	citizenshipQuery, err := goxpath.Compile(xpathQuery + `/citizenship`)
	if err != nil {
		return "", "", ""
	}
	citizenship := citizenshipQuery.Eval(xp).StringVal()

	return name, age, citizenship
}
```