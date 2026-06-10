function evaluate_expression(expr) {
  function tokenize(str) {
    const tokens = [];
    let i = 0;
    
    while (i < str.length) {
      if (/\s/.test(str[i])) {
        i++;
        continue;
      }
      
      if (/\d/.test(str[i])) {
        let num = '';
        while (i < str.length && /[\d.]/.test(str[i])) {
          num += str[i];
          i++;
        }
        if (!/^\d+(\.\d+)?$/.test(num)) {
          throw new Error('Invalid number format');
        }
        tokens.push({ type: 'number', value: parseFloat(num) });
      } else if (/[+\-*/%()]/.test(str[i])) {
        tokens.push({ type: 'operator', value: str[i] });
        i++;
      } else {
        throw new Error('Invalid character');
      }
    }
    
    return tokens;
  }
  
  function parse(tokens) {
    let current = 0;
    
    function peek() {
      return tokens[current];
    }
    
    function consume() {
      return tokens[current++];
    }
    
    function parseExpression() {
      let left = parseTerm();
      
      while (peek() && (peek().value === '+' || peek().value === '-')) {
        const op = consume().value;
        const right = parseTerm();
        left = op === '+' ? left + right : left - right;
      }
      
      return left;
    }
    
    function parseTerm() {
      let left = parseFactor();
      
      while (peek() && (peek().value === '*' || peek().value === '/' || peek().value === '%')) {
        const op = consume().value;
        const right = parseFactor();
        if (op === '*') {
          left = left * right;
        } else if (op === '/') {
          if (right === 0) {
            throw new Error('Division by zero');
          }
          left = left / right;
        } else {
          left = left % right;
        }
      }
      
      return left;
    }
    
    function parseFactor() {
      const token = peek();
      
      if (!token) {
        throw new Error('Unexpected end of expression');
      }
      
      if (token.type === 'number') {
        return consume().value;
      } else if (token.value === '(') {
        consume();
        const result = parseExpression();
        const closing = consume();
        if (!closing || closing.value !== ')') {
          throw new Error('Missing closing parenthesis');
        }
        return result;
      } else if (token.value === '-' || token.value === '+') {
        const op = consume().value;
        const value = parseFactor();
        return op === '-' ? -value : value;
      } else {
        throw new Error('Unexpected token');
      }
    }
    
    const result = parseExpression();
    
    if (current !== tokens.length) {
      throw new Error('Unexpected token at end');
    }
    
    return result;
  }
  
  try {
    if (!expr || typeof expr !== 'string') {
      return '';
    }
    
    if (!/^[\d\s+\-*/()%.]*$/.test(expr)) {
      return '';
    }
    
    if (expr.trim() === '') {
      return '';
    }
    
    const tokens = tokenize(expr);
    
    if (tokens.length === 0) {
      return '';
    }
    
    const result = parse(tokens);
    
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
