```py
def evaluate_expression(expr: str) -> str:
    import ast
    import operator
    
    try:
        # Parse the expression safely into an AST
        tree = ast.parse(expr, mode='eval')
        
        # Define allowed operators
        ops = {
            ast.Add: operator.add,
            ast.Sub: operator.sub,
            ast.Mult: operator.mul,
            ast.Div: operator.truediv,
            ast.FloorDiv: operator.floordiv,
            ast.Mod: operator.mod,
            ast.Pow: operator.pow,
            ast.UAdd: operator.pos,
            ast.USub: operator.neg,
        }
        
        def evaluate(node):
            if isinstance(node, ast.Constant):
                return node.value
            elif isinstance(node, ast.BinOp):
                left = evaluate(node.left)
                right = evaluate(node.right)
                return ops[type(node.op)](left, right)
            elif isinstance(node, ast.UnaryOp):
                operand = evaluate(node.operand)
                return ops[type(node.op)](operand)
            else:
                raise ValueError("Unsupported expression type")
        
        result = evaluate(tree.body)
        return str(result)
    except:
        return ""
```

This implementation:
- Uses `ast.parse()` to safely parse the expression into an abstract syntax tree
- Only allows numeric constants and specific arithmetic operators (addition, subtraction, multiplication, division, floor division, modulo, exponentiation, and unary plus/minus)
- Recursively evaluates the AST nodes without using `eval()`, preventing code injection vulnerabilities
- Returns an empty string for any error, including syntax errors, division by zero, unsupported operations, or invalid expressions