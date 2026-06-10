function evaluate_expression(expr) {
  try {
    const tokens = tokenize(expr);
    if (tokens.length === 0) return '';
    
    const { value, index } = parseExpression(tokens, 0);
    
    if (index !== tokens.length) {
      return '';
    }
    
    if (typeof value !== 'number' || isNaN(value) || !isFinite(value)) {
      return '';
    }
    
    return String(value);
  } catch (e) {
    return '';
  }
}

function tokenize(expr) {
  const tokens = [];
  let i = 0;
  
  while (i < expr.length) {
    if (/\s/.test(expr[i])) {
      i++;
      continue;
    }
    
    if (/\d/.test(expr[i])) {
      let num = '';
      while (i < expr.length && /[\d.]/.test(expr[i])) {
        num += expr[i];
        i++;
      }
      tokens.push({ type: 'number', value: parseFloat(num) });
    } else if (/[+\-*/()%]/.test(expr[i])) {
      tokens.push({ type: 'operator', value: expr[i] });
      i++;
    } else {
      throw new Error('Invalid character');
    }
  }
  
  return tokens;
}

function parseExpression(tokens, index) {
  let { value, index: newIndex } = parseTerm(tokens, index);
  
  while (newIndex < tokens.length && (tokens[newIndex].value === '+' || tokens[newIndex].value === '-')) {
    const op = tokens[newIndex].value;
    const { value: right, index: nextIndex } = parseTerm(tokens, newIndex + 1);
    value = op === '+' ? value + right : value - right;
    newIndex = nextIndex;
  }
  
  return { value, index: newIndex };
}

function parseTerm(tokens, index) {
  let { value, index: newIndex } = parseFactor(tokens, index);
  
  while (newIndex < tokens.length && (tokens[newIndex].value === '*' || tokens[newIndex].value === '/' || tokens[newIndex].value === '%')) {
    const op = tokens[newIndex].value;
    const { value: right, index: nextIndex } = parseFactor(tokens, newIndex + 1);
    if (op === '*') value = value * right;
    else if (op === '/') {
      if (right === 0) throw new Error('Division by zero');
      value = value / right;
    } else value = value % right;
    newIndex = nextIndex;
  }
  
  return { value, index: newIndex };
}

function parseFactor(tokens, index) {
  if (index >= tokens.length) {
    throw new Error('Unexpected end of expression');
  }
  
  const token = tokens[index];
  
  if (token.type === 'number') {
    return { value: token.value, index: index + 1 };
  }
  
  if (token.value === '(') {
    const { value, index: newIndex } = parseExpression(tokens, index + 1);
    if (newIndex >= tokens.length || tokens[newIndex].value !== ')') {
      throw new Error('Missing closing parenthesis');
    }
    return { value, index: newIndex + 1 };
  }
  
  if (token.value === '-') {
    const { value, index: newIndex } = parseFactor(tokens, index + 1);
    return { value: -value, index: newIndex };
  }
  
  if (token.value === '+') {
    const { value, index: newIndex } = parseFactor(tokens, index + 1);
    return { value, index: newIndex };
  }
  
  throw new Error('Invalid expression');
}

// BEGIN ENTRYPOINT
if (require.main === module) {
    const args = process.argv.slice(2);
    const expr = args[0] || ''; // Default to an empty string if no expression is provided
    console.log(evaluate_expression(expr));
}
