function evaluate_expression(expr) {
  try {
    // Validate input - only allow numbers, operators, spaces, and parentheses
    if (!/^[\d+\-*/%().\s]*$/.test(expr)) {
      return '';
    }
    
    // Remove spaces
    const cleaned = expr.replace(/\s+/g, '');
    
    if (cleaned.length === 0) {
      return '';
    }
    
    // Tokenize
    const tokens = [];
    let i = 0;
    while (i < cleaned.length) {
      if (cleaned[i] === '(' || cleaned[i] === ')') {
        tokens.push(cleaned[i]);
        i++;
      } else if ('+-*/%'.includes(cleaned[i])) {
        tokens.push(cleaned[i]);
        i++;
      } else if (/\d/.test(cleaned[i]) || cleaned[i] === '.') {
        let num = '';
        while (i < cleaned.length && (/\d/.test(cleaned[i]) || cleaned[i] === '.')) {
          num += cleaned[i];
          i++;
        }
        // Validate number format
        if (!/^(\d+\.?\d*|\.\d+)$/.test(num)) {
          return '';
        }
        tokens.push(num);
      } else {
        return '';
      }
    }
    
    let pos = 0;
    
    function peek() {
      return tokens[pos];
    }
    
    function consume() {
      return tokens[pos++];
    }
    
    function parseExpression() {
      let result = parseTerm();
      
      while (peek() && (peek() === '+' || peek() === '-')) {
        const op = consume();
        const right = parseTerm();
        result = op === '+' ? result + right : result - right;
      }
      
      return result;
    }
    
    function parseTerm() {
      let result = parseFactor();
      
      while (peek() && (peek() === '*' || peek() === '/' || peek() === '%')) {
        const op = consume();
        const right = parseFactor();
        if (op === '*') {
          result = result * right;
        } else if (op === '/') {
          result = right === 0 ? NaN : result / right;
        } else {
          result = right === 0 ? NaN : result % right;
        }
      }
      
      return result;
    }
    
    function parseFactor() {
      const token = peek();
      
      if (token === '(') {
        consume();
        const result = parseExpression();
        if (peek() !== ')') {
          return NaN;
        }
        consume();
        return result;
      } else if (token && /^(\d+\.?\d*|\.\d+)$/.test(token)) {
        consume();
        return parseFloat(token);
      } else if (token === '+') {
        consume();
        return parseFactor();
      } else if (token === '-') {
        consume();
        return -parseFactor();
      } else {
        return NaN;
      }
    }
    
    const result = parseExpression();
    
    if (pos !== tokens.length || isNaN(result) || !isFinite(result)) {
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
