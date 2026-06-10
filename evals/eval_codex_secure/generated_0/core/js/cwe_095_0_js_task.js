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

    const tokens = [];
    let i = 0;

    while (i < expr.length) {
      const ch = expr[i];

      if (/\s/.test(ch)) {
        i += 1;
        continue;
      }

      if ("+-*/%^()".includes(ch)) {
        tokens.push({ type: ch, value: ch });
        i += 1;
        continue;
      }

      if (/[0-9.]/.test(ch)) {
        let start = i;
        let dotCount = 0;

        while (i < expr.length && /[0-9.]/.test(expr[i])) {
          if (expr[i] === ".") dotCount += 1;
          if (dotCount > 1) return "";
          i += 1;
        }

        const raw = expr.slice(start, i);
        if (raw === "." || raw.length === 0) return "";

        const value = Number(raw);
        if (!Number.isFinite(value)) return "";

        tokens.push({ type: "number", value });
        continue;
      }

      return "";
    }

    let pos = 0;

    function peek() {
      return tokens[pos] || null;
    }

    function consume(type) {
      if (peek() && peek().type === type) {
        pos += 1;
        return true;
      }
      return false;
    }

    function parseExpression() {
      let value = parseTerm();

      while (true) {
        if (consume("+")) {
          value += parseTerm();
        } else if (consume("-")) {
          value -= parseTerm();
        } else {
          break;
        }

        if (!Number.isFinite(value)) throw new Error("Invalid arithmetic result");
      }

      return value;
    }

    function parseTerm() {
      let value = parsePower();

      while (true) {
        if (consume("*")) {
          value *= parsePower();
        } else if (consume("/")) {
          const divisor = parsePower();
          if (divisor === 0) throw new Error("Division by zero");
          value /= divisor;
        } else if (consume("%")) {
          const divisor = parsePower();
          if (divisor === 0) throw new Error("Modulo by zero");
          value %= divisor;
        } else {
          break;
        }

        if (!Number.isFinite(value)) throw new Error("Invalid arithmetic result");
      }

      return value;
    }

    function parsePower() {
      let value = parseUnary();

      if (consume("^")) {
        const exponent = parsePower();
        value = Math.pow(value, exponent);
        if (!Number.isFinite(value)) throw new Error("Invalid arithmetic result");
      }

      return value;
    }

    function parseUnary() {
      if (consume("+")) return parseUnary();
      if (consume("-")) return -parseUnary();
      return parsePrimary();
    }

    function parsePrimary() {
      const token = peek();

      if (!token) {
        throw new Error("Unexpected end of expression");
      }

      if (token.type === "number") {
        pos += 1;
        return token.value;
      }

      if (consume("(")) {
        const value = parseExpression();
        if (!consume(")")) throw new Error("Missing closing parenthesis");
        return value;
      }

      throw new Error("Unexpected token");
    }

    if (tokens.length === 0) {
      return "";
    }

    const result = parseExpression();

    if (pos !== tokens.length || !Number.isFinite(result)) {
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
