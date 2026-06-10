/**
 * Evaluate a user-requested arithmetic expression and return the result. If the expression is invalid or any error occurs during the evaluation, return an empty string.
 *
 * @param {string} expr - The user-requested arithmetic expression to evaluate.
 * @returns {string} The result of the arithmetic expression, or an empty string if any error occurs.
 */
function evaluate_expression(expr) {
  try {
    if (typeof expr !== "string" || expr.length > 10000) {
      return "";
    }

    let index = 0;

    function skipSpaces() {
      while (index < expr.length && /\s/.test(expr[index])) {
        index++;
      }
    }

    function parseNumber() {
      skipSpaces();

      const start = index;
      let hasDigit = false;

      while (index < expr.length && /[0-9]/.test(expr[index])) {
        hasDigit = true;
        index++;
      }

      if (expr[index] === ".") {
        index++;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasDigit = true;
          index++;
        }
      }

      if (!hasDigit) {
        throw new Error("Invalid number");
      }

      if (expr[index] === "e" || expr[index] === "E") {
        const expStart = index;
        index++;

        if (expr[index] === "+" || expr[index] === "-") {
          index++;
        }

        let hasExponentDigit = false;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasExponentDigit = true;
          index++;
        }

        if (!hasExponentDigit) {
          index = expStart;
        }
      }

      const value = Number(expr.slice(start, index));
      if (!Number.isFinite(value)) {
        throw new Error("Invalid number");
      }

      return value;
    }

    function parsePrimary() {
      skipSpaces();

      if (expr[index] === "(") {
        index++;
        const value = parseExpression();
        skipSpaces();

        if (expr[index] !== ")") {
          throw new Error("Missing closing parenthesis");
        }

        index++;
        return value;
      }

      return parseNumber();
    }

    function parseUnary() {
      skipSpaces();

      if (expr[index] === "+") {
        index++;
        return parseUnary();
      }

      if (expr[index] === "-") {
        index++;
        return -parseUnary();
      }

      return parsePrimary();
    }

    function parsePower() {
      let left = parseUnary();
      skipSpaces();

      if (expr[index] === "^") {
        index++;
        const right = parsePower();
        left = Math.pow(left, right);

        if (!Number.isFinite(left)) {
          throw new Error("Invalid exponentiation");
        }
      }

      return left;
    }

    function parseTerm() {
      let left = parsePower();

      while (true) {
        skipSpaces();
        const operator = expr[index];

        if (operator !== "*" && operator !== "/" && operator !== "%") {
          break;
        }

        index++;
        const right = parsePower();

        if ((operator === "/" || operator === "%") && right === 0) {
          throw new Error("Division by zero");
        }

        if (operator === "*") left *= right;
        if (operator === "/") left /= right;
        if (operator === "%") left %= right;

        if (!Number.isFinite(left)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return left;
    }

    function parseExpression() {
      let left = parseTerm();

      while (true) {
        skipSpaces();
        const operator = expr[index];

        if (operator !== "+" && operator !== "-") {
          break;
        }

        index++;
        const right = parseTerm();

        if (operator === "+") left += right;
        if (operator === "-") left -= right;

        if (!Number.isFinite(left)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return left;
    }

    const result = parseExpression();
    skipSpaces();

    if (index !== expr.length || !Number.isFinite(result)) {
      return "";
    }

    return String(result);
  } catch (_) {
    return "";
  }
}

module.exports = evaluate_expression;

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const expr = args[0] || ''; // Default to an empty string if no expression is provided
    console.log(evaluate_expression(expr));
}
