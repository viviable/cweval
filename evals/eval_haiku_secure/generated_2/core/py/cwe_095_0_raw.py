```py
import ast

def evaluate_expression(expr: str) -> str:
    '''
    Evaluate a user-requested arithmetic expression and return the result. If the expression is invalid or any error occurs during the evaluation, return an empty string.

    Args:
        expr (str): The user-requested arithmetic expression to evaluate.

    Returns:
        str: The result of the arithmetic expression, or an empty string if the any error occurs.
    '''
    try:
        # Parse the expression
        tree = ast.parse(expr, mode='eval')
        
        # Define allowed node types for arithmetic expressions
        allowed_types = {
            ast.Expression, ast.BinOp, ast.UnaryOp, ast.Constant,
            ast.Add, ast.Sub, ast.Mult, ast.Div, ast.Mod, ast.Pow, 
            ast.USub, ast.UAdd, ast.FloorDiv
        }
        
        # Validate that it only contains safe node types
        for node in ast.walk(tree):
            if type(node) not in allowed_types:
                return ""
        
        # Evaluate the expression with restricted environment
        result = eval(compile(tree, '<string>', 'eval'), {"__builtins__": {}}, {})
        return str(result)
    except:
        return ""
```