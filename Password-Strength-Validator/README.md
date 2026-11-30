# Passcheck: password strength validator

A browser-based password checker that scores passwords by estimated entropy and known weak patterns, so a password
can't look strong just by ticking every character-class box at minimum length.

## Features

- A strength meter with five levels (Weak, Fair, Good, Strong, Excellent) that updates on every keystroke.
- Seven live rules: at least 8 characters, lowercase, uppercase, number, symbol, not a common password, and no
  repeated runs (`aaa`) or sequential runs (`1234`, `abcd`).
- An estimated crack time based on entropy (`length × log2(character pool)`) at 10 billion guesses per second.
- A show/hide toggle for the password field.
- Nothing leaves the page: no form submission, no network requests, and the password is never stored.

## Run it

Open `index.html`, or serve the folder:

```bash
python3 -m http.server 8000     # then open http://localhost:8000
```

## How scoring works

1. Each rule is checked on its own.
2. A password found in the common-password list is capped at Weak, however long it is.
3. Otherwise the level depends on both the number of rules passed and the entropy in bits. For example, Strong needs
   6 rules and 60 bits, and Excellent needs all 7 rules and 80 bits.

| File | Role |
|---|---|
| `index.html` | Input, rule list and meter |
| `css/style.css` | Dark UI with traffic-light strength colours |
| `js/common-passwords.js` | A sample of 70 commonly leaked passwords |
| `js/validator.js` | Rule checks, entropy, crack-time estimate and rendering |

## Limitations

- The crack time is illustrative. It assumes one fixed guess rate for an offline attack and doesn't model a specific
  hash. Slow hashes such as bcrypt, scrypt and Argon2 would make real estimates much longer.
- The common-password list is a small sample, not a breach database. A real deployment would check against something
  like the Have I Been Pwned range API.
