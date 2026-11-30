# Fieldstore: shopping cart

A front-end shopping cart in plain HTML, CSS and JavaScript, with no framework, build step or backend. It's a demo of
DOM rendering, client-side state and pricing rules that update as you change quantities.

## Features

- Six products rendered from a JavaScript array. "Add to cart" turns into a quantity stepper once an item is in the
  cart.
- A slide-out cart panel with an overlay, `Esc` to close and an item-count badge.
- Subtotal, discount, shipping and total recalculate on every change.
- Volume pricing per line: 10% off at 3 or more of the same item, 15% off at 5 or more.
- Shipping is a flat $6.50 and becomes free once the order reaches $75 after discounts. The cart shows how much more
  you need for free shipping.
- The cart is saved to `localStorage`, so a reload keeps it.
- Checkout is a demo: it clears the cart and shows a confirmation. There is no payment.

## Run it

Open `index.html`, or serve the folder:

```bash
python3 -m http.server 8000     # then open http://localhost:8000
```

## How it works

| File | Role |
|---|---|
| `index.html` | Product grid, cart panel and order summary |
| `css/style.css` | Design tokens, cards, cart panel, responsive layout |
| `js/products.js` | Product catalog, discount tiers and shipping settings |
| `js/cart.js` | Cart state, rendering, event handling and persistence |

The cart is a single `Map` of product ID to quantity. Every change goes through one function, `setQuantity()`, which
updates the map, re-renders the grid and the cart panel, and saves to `localStorage`. With one place where the cart
can change, the UI and the state can't drift apart.

Clicks are handled with event delegation: one listener on the product grid and one on the cart panel. Re-rendering
the buttons never leaves stale listeners behind.
