# Passcheck — Real-Time Password Strength Validator

A client-side security utility that scores a password in real time
against actual cracking behavior — character-set entropy, known-leaked
password lists, and repeated/sequential pattern detection — rather than
just checking a length threshold.

## What's inside

- **Live strength meter** — 6-tier scale (empty → weak → fair → good →
  strong → excellent), updates on every keystroke.
- **Rule checklist** — length, lowercase, uppercase, number, symbol,
  not-a-common-password, no repeated/sequential runs (e.g. `aaa`,
  `1234`, `abcd`). Each rule shows a live pass/fail indicator.
- **Estimated crack time** — computed from character-pool entropy
  (`length × log2(pool size)`) against an illustrative offline-attack
  guess rate, so "strong" is grounded in a real number rather than a
  vague label.
- **Show/hide toggle** for the password field.
- **Everything runs in the browser.** No form submission, no network
  request, no `localStorage` of the password itself — nothing is
  logged or transmitted.

## Run it

No build step — just open `index.html` in a browser, or serve the
folder locally:

```bash
python3 -m http.server 8000
# then open http://localhost:8000
```

## Files

| File | Purpose |
|---|---|
| `index.html` | Page structure, rule list, meter markup |
| `css/style.css` | Dark, security-tool-style UI, traffic-light strength colors |
| `js/common-passwords.js` | Small sample leaked-password list used by the "common" rule |
| `js/validator.js` | All scoring logic: rule checks, entropy, crack-time estimate, rendering |

## How scoring works

1. Each of the 7 rules (`length`, `lower`, `upper`, `number`, `symbol`,
   `common`, `repeat`) is evaluated independently.
2. If the password matches a known-leaked password exactly, the score
   is capped at **Weak** regardless of length or complexity — a long
   but common password is not actually strong.
3. Otherwise, the score climbs from 1–5 based on how many rules pass
   *and* the estimated entropy in bits, so a password can't reach
   "Excellent" just by satisfying every character-class checkbox with
   the minimum length.

## Notes on the crack-time estimate

The "time to crack" figure is illustrative: it assumes a fixed
guesses-per-second rate for an offline attack against a weakly hashed
credential. It's meant to make the abstract idea of entropy concrete,
not to model any specific hashing algorithm's real-world cost (bcrypt,
scrypt, and Argon2 are all far slower than the number this uses, which
would make a real strong password's estimate even better).

## Design notes

The common-password list here is a small illustrative sample (~70
entries), not a production breach database. A real deployment would
check against something like the Have I Been Pwned k-anonymity API
instead of a static client-side list.
