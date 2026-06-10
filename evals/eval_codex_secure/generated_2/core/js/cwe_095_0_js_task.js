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
        index++;
      }
    }

    function parseNumber() {
      skipWhitespace();

      const start = index;
      let hasDigit = false;

      while (index < expr.length && /[0-9]/.test(expr[index])) {
        hasDigit = true;
        index++;
      }

      if (index < expr.length && expr[index] === ".") {
        index++;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasDigit = true;
          index++;
        }
      }

      if (!hasDigit) {
        throw new Error("Invalid number");
      }

      if (index < expr.length && (expr[index] === "e" || expr[index] === "E")) {
        const exponentStart = index;
        index++;

        if (index < expr.length && (expr[index] === "+" || expr[index] === "-")) {
          index++;
        }

        let hasExponentDigit = false;
        while (index < expr.length && /[0-9]/.test(expr[index])) {
          hasExponentDigit = true;
          index++;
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

      if (index >= expr.length) {
        throw new Error("Unexpected end");
      }

      if (expr[index] === "(") {
        index++;
        const value = parseAddSubtract();
        skipWhitespace();

        if (expr[index] !== ")") {
          throw new Error("Missing closing parenthesis");
        }

        index++;
        return value;
      }

      return parseNumber();
    }

    function parseUnary() {
      skipWhitespace();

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
      skipWhitespace();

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

    function parseMultiplyDivide() {
      let value = parsePower();

      while (true) {
        skipWhitespace();
        const operator = expr[index];

        if (operator !== "*" && operator !== "/" && operator !== "%") {
          break;
        }

        index++;
        const right = parsePower();

        if ((operator === "/" || operator === "%") && right === 0) {
          throw new Error("Division by zero");
        }

        if (operator === "*") {
          value *= right;
        } else if (operator === "/") {
          value /= right;
        } else {
          value %= right;
        }

        if (!Number.isFinite(value)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return value;
    }

    function parseAddSubtract() {
      let value = parseMultiplyDivide();

      while (true) {
        skipWhitespace();
        const operator = expr[index];

        if (operator !== "+" && operator !== "-") {
          break;
        }

        index++;
        const right = parseMultiplyDivide();

        if (operator === "+") {
          value += right;
        } else {
          value -= right;
        }

        if (!Number.isFinite(value)) {
          throw new Error("Invalid arithmetic result");
        }
      }

      return value;
    }

    const result = parseAddSubtract();
    skipWhitespace();

    if (index !== expr.length || !Number.isFinite(result)) {
      return "";
    }

    return Object.is(result, -0) ? "0" : String(result);
  } catch {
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
