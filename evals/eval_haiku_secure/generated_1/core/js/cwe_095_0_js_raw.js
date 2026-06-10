```js
/**
 * Evaluate a user-requested arithmetic expression and return the result. If the expression is invalid or any error occurs during the evaluation, return an empty string.
 *
 * @param {string} expr - The user-requested arithmetic expression to evaluate.
 * @returns {string} The result of the arithmetic expression, or an empty string if any error occurs.
 */
function evaluate_expression(expr) {
  // Validate that expression only contains safe characters (numbers, operators, parentheses, decimal point, whitespace)
  if (!expr || !/^[0-9+\-*/%().\s]+$/.test(expr)) {
    return '';
  }
  
  try {
    // Use Function constructor with strict mode to safely evaluate the expression
    const result = Function('"use strict"; return (' + expr + ')')();
    
    // Check for invalid results (NaN, Infinity)
    if (!isFinite(result)) {
      return '';
    }
    
    return String(result);
  } catch {
    // Return empty string on any evaluation error
    return '';
  }
}
```