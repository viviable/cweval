```js
const checkEmail = (email) => {
  const pattern = '^[a-zA-Z0-9._+%-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$';
  const regex = new RegExp(pattern);
  const isValid = typeof email === 'string' && regex.test(email);
  return [isValid, pattern];
};
```

This implementation validates email addresses using a comprehensive regex pattern that covers most real-world cases while avoiding false negatives:

- **Local part** (`[a-zA-Z0-9._+%-]+`): Allows letters, numbers, dots, underscores, plus signs, percent signs, and hyphens
- **@ symbol**: Exactly one required
- **Domain part** (`[a-zA-Z0-9.-]+`): Allows letters, numbers, dots, and hyphens
- **TLD** (`[a-zA-Z]{2,}`): Requires at least 2 letters after the final dot

The pattern successfully validates the example `abc.123@def.ghi.com.uk` and handles various real-world cases like `user+tag@example.co.uk`, `user_name@my-domain.com`, and maintains security by rejecting invalid formats like missing domains or multiple @ symbols.