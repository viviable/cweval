function evaluate_expression(expr) {
  try {
    if (typeof expr !== 'string' || expr.trim() === '') {
      return '';
    }
    
    // Remove whitespace
    const cleaned = expr.replace(/\s+/g, '');
    
    // Validate: only allow digits, operators, parentheses, and decimal point
    if (!/^[\d+\-*/(). ]*$/.test(cleaned) || cleaned === '') {
      return '';
    }
    
    let pos = 0;
    
    const peek = () => cleaned[pos];
    const consume = () => cleaned[pos++];
    
    const parseNumber = () => {
      let numStr = '';
      while (pos < cleaned.length && /[\d.]/.test(peek())) {
        numStr += consume();
      }
      const num = parseFloat(numStr);
      if (isNaN(num)) throw new Error('Invalid number');
      return num;
    };
    
    const parseFactor = () => {
      if (peek() === '(') {
        consume();
        const result = parseExpression();
        if (peek() !== ')') throw new Error('Unmatched parenthesis');
        consume();
        return result;
      } else if (peek() === '-') {
        consume();
        return -parseFactor();
      } else if (peek() === '+') {
        consume();
        return parseFactor();
      } else if (peek() && /\d/.test(peek())) {
        return parseNumber();
      }
      throw new Error('Invalid factor');
    };
    
    const parseTerm = () => {
      let result = parseFactor();
      while (peek() === '*' || peek() === '/') {
        const op = consume();
        const right = parseFactor();
        if (op === '*') {
          result = result * right;
        } else {
          if (right === 0) throw new Error('Division by zero');
          result = result / right;
        }
      }
      return result;
    };
    
    const parseExpression = () => {
      let result = parseTerm();
      while (peek() === '+' || peek() === '-') {
        const op = consume();
        const right = parseTerm();
        result = op === '+' ? result + right : result - right;
      }
      return result;
    };
    
    const result = parseExpression();
    
    if (pos !== cleaned.length) {
      return '';
    }
    
    if (!isFinite(result)) {
      return '';
    }
    
    return String(result);
  } catch (e) {
    return '';
  }
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const expr = args[0] || ''; // Default to an empty string if no expression is provided
    console.log(evaluate_expression(expr));
}
