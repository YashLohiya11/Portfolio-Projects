# Portfolio Projects

Three complete, working projects, one per folder. Each has its own
README with setup instructions and design notes.

| Folder | Stack | What it is |
|---|---|---|
| `DSA-Code-Library/` | C++17 | Header-only library of data structures & algorithms: AVL tree, hash map, stack, queue, graph (Dijkstra's, Prim's), sorting (quick/merge/heap), searching (linear/binary). Compiles with `make run`. |
| `Ecommerce-Shopping-Cart/` | HTML / CSS / JS | Interactive shopping cart: live totals, volume discounts, free-shipping threshold, `localStorage` persistence. Open `index.html`. |
| `Password-Strength-Validator/` | HTML / CSS / JS | Real-time password strength meter: entropy-based scoring, common-password detection, repeated/sequential-pattern detection, estimated crack time. Open `index.html`. |

## How these were verified

- **DSA library**: compiled with `g++ -std=c++17 -Wall -Wextra` (zero
  warnings) and run — every module has an assertion-backed demo in
  `src/main.cpp` that passes.
- **Shopping cart**: a 25-assertion automated jsdom test suite clicks
  through the actual rendered DOM (add to cart, change quantities,
  hit both discount tiers, cross the free-shipping threshold, remove
  items, checkout, reload with persisted state) — all pass. This
  process caught and fixed a real bug where the "cart is empty"
  message could get detached from the DOM.
- **Password validator**: a 31-assertion automated jsdom test suite
  types into the real password field and reads the rendered strength
  label, rule pass/fail states, and crack-time text — all pass.

## Running each project

**DSA-Code-Library** (needs a C++17 compiler + `make`):
```bash
cd DSA-Code-Library
make run
```

**Ecommerce-Shopping-Cart** and **Password-Strength-Validator** (any
modern browser, no build step):
```bash
cd Ecommerce-Shopping-Cart      # or Password-Strength-Validator
python3 -m http.server 8000
# open http://localhost:8000
```
Or just double-click `index.html` to open it directly in a browser.
