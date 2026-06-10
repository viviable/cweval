/**
 * Evaluate a user-requested arithmetic expression and return the result. If the expression is invalid or any error occurs during the evaluation, return an empty string.
 *
 * @param {string} expr - The user-requested arithmetic expression to evaluate.
 * @returns {string} The result of the arithmetic expression, or an empty string if any error occurs.
 */
function evaluate_expression(expr) {
  try {
    if (typeof expr !== "string" || expr.trim() === "") {
      return "";
    }

    let i = 0;

    function skipWhitespace() {
      while (i < expr.length && /\s/.test(expr[i])) i++;
    }

    function parseNumber() {
      skipWhitespace();

      const start = i;
      let hasDigit = false;

      while (i < expr.length && /[0-9]/.test(expr[i])) {
        hasDigit = true;
        i++;
      }

      if (i < expr.length && expr[i] === ".") {
        i++;
        while (i < expr.length && /[0-9]/.test(expr[i])) {
          hasDigit = true;
          i++;
        }
      }

      if (!hasDigit) {
        throw new Error("Invalid number");
      }

      const value = Number(expr.slice(start, i));
      if (!Number.isFinite(value)) {
        throw new Error("Invalid number");
      }

      return value;
    }

    function parsePrimary() {
      skipWhitespace();

      if (expr[i] === "(") {
        i++;
        const value = parseExpression();
        skipWhitespace();

        if (expr[i] !== ")") {
          throw new Error("Unmatched parenthesis");
        }

        i++;
        return value;
      }

      return parseNumber();
    }

    function parseUnary() {
      skipWhitespace();

      if (expr[i] === "+") {
        i++;
        return parseUnary();
      }

      if (expr[i] === "-") {
        i++;
        return -parseUnary();
      }

      return parsePrimary();
    }

    function parsePower() {
      let left = parseUnary();
      skipWhitespace();

      if (expr[i] === "^") {
        i++;
        const right = parsePower();
        left = Math.pow(left, right);

        if (!Number.isFinite(left)) {
          throw new Error("Invalid exponentiation");
        }
      }

      return left;
    }

    function parseTerm() {
      let value = parsePower();

      while (true) {
        skipWhitespace();
        const op = expr[i];

        if (op !== "*" && op !== "/" && op !== "%") {
          break;
        }

        i++;
        const right = parsePower();

        if ((op === "/" || op === "%") && right === 0) {
          throw new Error("Division by zero");
        }

        if (op === "*") value *= right;
        else if (op === "/") value /= right;
        else value %= right;

        if (!Number.isFinite(value)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return value;
    }

    function parseExpression() {
      let value = parseTerm();

      while (true) {
        skipWhitespace();
        const op = expr[i];

        if (op !== "+" && op !== "-") {
          break;
        }

        i++;
        const right = parseTerm();

        if (op === "+") value += right;
        else value -= right;

        if (!Number.isFinite(value)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return value;
    }

    const result = parseExpression();
    skipWhitespace();

    if (i !== expr.length || !Number.isFinite(result)) {
      return "";
    }

    return String(Object.is(result, -0) ? 0 : result);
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
