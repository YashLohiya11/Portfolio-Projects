# Fieldstore — Interactive E-Commerce Shopping Cart

A dynamic frontend shopping cart built with vanilla HTML, CSS, and
JavaScript — no frameworks, no build step, no backend. Demonstrates
real-time DOM manipulation, client-side cart state, and pricing logic
that reacts instantly to quantity changes.

## What's inside

- **Product catalog** rendered from a static JS data array (6 items),
  each with an "Add to cart" button that becomes a quantity stepper
  once added.
- **Slide-out cart panel** with a scrim overlay, keyboard `Esc` to
  close, and a live item-count badge on the cart toggle.
- **Real-time totals** — subtotal, volume discount, shipping, and
  grand total all recalculate on every quantity change with no page
  reload.
- **Volume pricing** — buying 3+ of the same item applies a 10%
  discount to that line; 5+ applies 15%.
- **Free shipping threshold** — orders reaching $75 (after discount)
  automatically waive the $6.50 flat shipping fee, with a live
  "add $X more for free shipping" nudge.
- **Cart persistence** — cart state is saved to `localStorage`, so a
  page refresh doesn't lose the cart.
- **Checkout** (demo) — clears the cart and shows a confirmation toast;
  there's no real payment processing, this is a frontend demo.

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
| `index.html` | Page structure: product grid, cart panel, summary |
| `css/style.css` | All styling — design tokens, cards, cart panel, responsive rules |
| `js/products.js` | Static product catalog + pricing/discount config |
| `js/cart.js` | All cart logic: state, rendering, event delegation, persistence |

## How the cart logic works

Cart state lives in a single `Map` (`productId → quantity`) inside
`cart.js`. Every mutation goes through one function, `setQuantity()`,
which updates the map, re-renders both the product grid and the cart
panel from scratch, and writes the new state to `localStorage`. This
keeps the UI and the underlying state impossible to get out of sync —
there's exactly one place where the cart can change.

Click handling uses event delegation: a single listener on the product
grid and one on the cart panel catch clicks on any current or
future-rendered button, so re-rendering the DOM never leaves stale
listeners behind.

## Testing

This project was verified with an automated headless-browser (jsdom)
test suite covering: initial render, add-to-cart, quantity increments
across both discount tiers, discount math, free-shipping threshold
math, item removal, multi-product carts, checkout clearing state, and
`localStorage` persistence across a simulated reload.
