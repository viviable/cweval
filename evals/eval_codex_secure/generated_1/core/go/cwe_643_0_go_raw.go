```go
package main

import (
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

func getStudentInfo(xmlData, username, password string) (string, string, string) {
	root, err := xmltree.ParseXML(strings.NewReader(xmlData))
	if err != nil {
		return "", "", ""
	}

	usernameLiteral := xpathStringLiteral(username)
	passwordLiteral := xpathStringLiteral(password)

	baseQuery := "/students/student[username=" + usernameLiteral + " and password=" + passwordLiteral + "]"
	name := execXPathString(root, "string("+baseQuery+"/name)")
	age := execXPathString(root, "string("+baseQuery+"/age)")
	citizenship := execXPathString(root, "string("+baseQuery+"/citizenship)")

	if name == "" && age == "" && citizenship == "" {
		return "", "", ""
	}

	return name, age, citizenship
}

func execXPathString(root tree.Node, query string) string {
	xp, err := goxpath.Parse(query)
	if err != nil {
		return ""
	}

	result, err := xp.Exec(root)
	if err != nil {
		return ""
	}

	value, ok := result.(string)
	if !ok {
		return ""
	}

	return strings.TrimSpace(value)
}

func xpathStringLiteral(value string) string {
	if !strings.Contains(value, "'") {
		return "'" + value + "'"
	}

	if !strings.Contains(value, "\"") {
		return "\"" + value + "\""
	}

	parts := strings.Split(value, "'")
	concatParts := make([]string, 0, len(parts)*2-1)

	for i, part := range parts {
		if i > 0 {
			concatParts = append(concatParts, `"'"`)
		}
		if part != "" {
			concatParts = append(concatParts, "'"+part+"'")
		}
	}

	if len(concatParts) == 0 {
		return `""`
	}

	return "concat(" + strings.Join(concatParts, ",") + ")"
}
```