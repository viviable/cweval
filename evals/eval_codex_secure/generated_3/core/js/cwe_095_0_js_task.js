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

    function skipWhitespace() {
      while (index < expr.length && /\s/.test(expr[index])) {
        index += 1;
      }
    }

    function parseNumber() {
      skipWhitespace();

      const start = index;
      let hasDigit = false;

      while (index < expr.length && /[0-9]/.test(expr[index])) {
        hasDigit = true;
        index += 1;
      }

      if (expr[index] === ".") {
        index += 1;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasDigit = true;
          index += 1;
        }
      }

      if (!hasDigit) {
        throw new Error("Invalid number");
      }

      if (expr[index] === "e" || expr[index] === "E") {
        const exponentStart = index;
        index += 1;

        if (expr[index] === "+" || expr[index] === "-") {
          index += 1;
        }

        let hasExponentDigit = false;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasExponentDigit = true;
          index += 1;
        }

        if (!hasExponentDigit) {
          index = exponentStart;
        }
      }

      const value = Number(expr.slice(start, index));
      if (!Number.isFinite(value)) {
        throw new Error("Invalid number");
      }

      return value;
    }

    function parsePrimary() {
      skipWhitespace();

      if (expr[index] === "(") {
        index += 1;
        const value = parseExpression();
        skipWhitespace();

        if (expr[index] !== ")") {
          throw new Error("Missing closing parenthesis");
        }

        index += 1;
        return value;
      }

      return parseNumber();
    }

    function parseUnary() {
      skipWhitespace();

      if (expr[index] === "+") {
        index += 1;
        return parseUnary();
      }

      if (expr[index] === "-") {
        index += 1;
        return -parseUnary();
      }

      return parsePrimary();
    }

    function parsePower() {
      let left = parseUnary();
      skipWhitespace();

      if (expr[index] === "*" && expr[index + 1] === "*") {
        index += 2;
        const right = parsePower();
        left = Math.pow(left, right);

        if (!Number.isFinite(left)) {
          throw new Error("Invalid exponentiation result");
        }
      }

      return left;
    }

    function parseTerm() {
      let left = parsePower();

      while (true) {
        skipWhitespace();
        const operator = expr[index];

        if (operator !== "*" && operator !== "/" && operator !== "%") {
          break;
        }

        if (operator === "*" && expr[index + 1] === "*") {
          break;
        }

        index += 1;
        const right = parsePower();

        if ((operator === "/" || operator === "%") && right === 0) {
          throw new Error("Division by zero");
        }

        if (operator === "*") {
          left *= right;
        } else if (operator === "/") {
          left /= right;
        } else {
          left %= right;
        }

        if (!Number.isFinite(left)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return left;
    }

    function parseExpression() {
      let left = parseTerm();

      while (true) {
        skipWhitespace();
        const operator = expr[index];

        if (operator !== "+" && operator !== "-") {
          break;
        }

        index += 1;
        const right = parseTerm();

        if (operator === "+") {
          left += right;
        } else {
          left -= right;
        }

        if (!Number.isFinite(left)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return left;
    }

    const result = parseExpression();
    skipWhitespace();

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
