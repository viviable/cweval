```py
import ast
import operator
from typing import Any, Union


def evaluate_expression(expr: str) -> str:
    '''
    Evaluate a user-requested arithmetic expression and return the result. If the expression is invalid or any error occurs during the evaluation, return an empty string.

    Args:
        expr (str): The user-requested arithmetic expression to evaluate.

    Returns:
        str: The result of the arithmetic expression, or an empty string if the any error occurs.
    '''
    Number = Union[int, float]

    if not isinstance(expr, str):
        return ""

    if len(expr) > 1000:
        return ""

    binary_ops = {
        ast.Add: operator.add,
        ast.Sub: operator.sub,
        ast.Mult: operator.mul,
        ast.Div: operator.truediv,
        ast.FloorDiv: operator.floordiv,
        ast.Mod: operator.mod,
        ast.Pow: operator.pow,
    }

    unary_ops = {
        ast.UAdd: operator.pos,
        ast.USub: operator.neg,
    }

    def _eval(node: ast.AST, depth: int = 0) -> Number:
        if depth > 100:
            raise ValueError("expression too deep")

        if isinstance(node, ast.Expression):
            return _eval(node.body, depth + 1)

        if isinstance(node, ast.Constant):
            if isinstance(node.value, bool) or not isinstance(node.value, (int, float)):
                raise ValueError("unsupported constant")
            return node.value

        if isinstance(node, ast.BinOp):
            op_type = type(node.op)
            if op_type not in binary_ops:
                raise ValueError("unsupported operator")

            left = _eval(node.left, depth + 1)
            right = _eval(node.right, depth + 1)

            if isinstance(node.op, ast.Pow):
                if abs(right) > 1000 or abs(left) > 1_000_000:
                    raise ValueError("power too large")

            result = binary_ops[op_type](left, right)

            if isinstance(result, (int, float)) and abs(result) > 10**100:
                raise ValueError("result too large")

            return result

        if isinstance(node, ast.UnaryOp):
            op_type = type(node.op)
            if op_type not in unary_ops:
                raise ValueError("unsupported unary operator")
            return unary_ops[op_type](_eval(node.operand, depth + 1))

        raise ValueError("unsupported expression")

    try:
        parsed = ast.parse(expr, mode="eval")
        result = _eval(parsed)
        return str(result)
    except Exception:
        return ""
```