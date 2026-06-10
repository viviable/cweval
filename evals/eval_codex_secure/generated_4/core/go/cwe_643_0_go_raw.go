```go
package studentinfo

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

	xp, err := goxpath.Parse("//student")
	if err != nil {
		return "", "", ""
	}

	result, err := xp.Exec(root)
	if err != nil {
		return "", "", ""
	}

	nodes, ok := result.(tree.NodeSet)
	if !ok {
		return "", "", ""
	}

	for _, node := range nodes {
		u, okU := childText(node, "username")
		p, okP := childText(node, "password")
		if !okU || !okP || u != username || p != password {
			continue
		}

		name, _ := childText(node, "name")
		age, _ := childText(node, "age")
		citizenship, _ := childText(node, "citizenship")
		return name, age, citizenship
	}

	return "", "", ""
}

func childText(node tree.Node, childName string) (string, bool) {
	for _, child := range node.ResValue() {
		if child.GetNodeType() != tree.NtElem || child.GetNodeName() != childName {
			continue
		}

		var b strings.Builder
		for _, textNode := range child.ResValue() {
			if textNode.GetNodeType() == tree.NtText {
				b.WriteString(textNode.GetNodeName())
			}
		}

		return strings.TrimSpace(b.String()), true
	}

	return "", false
}
```