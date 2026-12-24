# Passcheck: password strength checker

Shows how long a password would hold out against someone cracking it. It runs entirely in the browser.

**[Try it live](https://yashlohiya11.github.io/demos/passcheck/)**

## Why it was rewritten

The first version scored a password by its length and character types. It rated `Password123!` as **Strong** and gave it
thousands of centuries. In reality that password falls at once, because crackers don't try characters at random: they
start with leaked passwords and the usual changes to them.

The current version works the way a cracker does:

| Password | First version | Now |
|---|---|---|
| `Password123!` | Strong, 7,546 centuries | Weak, less than a second |
| `P@ssw0rd2026!` | Excellent, 709,293 centuries | Weak, less than a second |
| `mango river cobalt seventeen` | Good | Good, 2 years |
| `x7#Kp2!vQ9zL` | Strong | Excellent, 97,342 years |

## How scoring works

1. The password is split into pieces a cracker would recognise: common passwords (also reversed, or with swaps like `@`
   for `a`), words and names, sequences such as `1234` and `qwerty`, repeats, years and dates. What's left is random.
2. Each piece gets a price in guesses. A common password costs its rank in the list. A random character costs up to 95.
3. A dynamic-programming search finds the cheapest way to build the whole password from those pieces.
4. The level comes from the time that takes at 10 billion guesses a second:

| Level | Holds out for |
|---|---|
| Weak | under an hour |
| Fair | under 30 days |
| Good | under 10 years |
| Strong | under 10,000 years |
| Excellent | longer |

The approach follows [zxcvbn](https://github.com/dropbox/zxcvbn) (Wheeler, USENIX Security 2016). This is a small
version written from scratch, with no libraries.

## Run it

Open `index.html`. There is no build step, and the page makes no network requests.

```bash
node --test     # 10 tests for the scoring
```

| File | Role |
|---|---|
| `index.html`, `css/style.css` | The page |
| `js/strength.js` | Scoring, with no page code, so the tests can run it in Node |
| `js/validator.js` | Reads the input and shows the result |
| `js/common-passwords.js` | The 10,000 most common leaked passwords, from [SecLists](https://github.com/danielmiessler/SecLists) (MIT) |
| `tests/strength.test.js` | Tests |

## Limitations

- The time assumes a stolen password with weak protection. Slow hashes such as bcrypt, scrypt and Argon2 make cracking far
  slower.
- Words are recognised by how they read, not from a dictionary, so some random letters may be priced as a word.
- The list is a fixed sample. A real sign-up form should also check a live breach database such as Have I Been Pwned.
