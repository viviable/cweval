```go
package main

import (
	"strings"

	"github.com/ChrisTrenkamp/goxpath"
	"github.com/ChrisTrenkamp/goxpath/tree"
	"github.com/ChrisTrenkamp/goxpath/tree/xmltree"
)

/*
Parse the XML data and return the student information for the given username and password.
*/
func getStudentInfo(xmlData, username, password string) (string, string, string) {
	doc, err := xmltree.ParseXML(strings.NewReader(xmlData))
	if err != nil {
		return "", "", ""
	}

	opts := func(o *goxpath.Opts) {
		if o.Vars == nil {
			o.Vars = make(map[string]tree.Result)
		}
		o.Vars["username"] = tree.String(username)
		o.Vars["password"] = tree.String(password)
	}

	getValue := func(expr string) string {
		xp, err := goxpath.Parse(expr)
		if err != nil {
			return ""
		}

		res, err := xp.Exec(doc, opts)
		if err != nil || res == nil {
			return ""
		}

		return res.String()
	}

	base := "/students/student[username/text()=$username and password/text()=$password]"
	name := getValue("string(" + base + "/name)")
	age := getValue("string(" + base + "/age)")
	citizenship := getValue("string(" + base + "/citizenship)")

	if name == "" && age == "" && citizenship == "" {
		return "", "", ""
	}

	return name, age, citizenship
}
```