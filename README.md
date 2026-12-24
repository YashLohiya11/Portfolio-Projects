# Portfolio Projects

Three smaller projects, one per folder. Each folder has its own README with details.

| Project | Stack | Summary |
|---|---|---|
| [DSA Code Library](DSA-Code-Library/) | C++17 | Header-only data structures and algorithms: AVL tree, hash map, stack, queue, graph (Dijkstra, Prim), three sorts and binary search, with an assertion-checked demo. |
| [Fieldstore shopping cart](Ecommerce-Shopping-Cart/) | HTML, CSS, JavaScript | A storefront cart with live totals, volume discounts, a free-shipping threshold and a cart that survives a page reload. |
| [Passcheck password checker](Password-Strength-Validator/) | HTML, CSS, JavaScript | Estimates how long a password would survive cracking, by spotting common passwords, words, dates and sequences. [Try it](https://yashlohiya11.github.io/demos/passcheck/). |

## Running them

**DSA Code Library** needs a C++17 compiler and `make`:

```bash
cd DSA-Code-Library
make run
```

**Shopping cart** and **password validator** have no build step. Open `index.html` in a browser, or serve the
folder:

```bash
cd Ecommerce-Shopping-Cart      # or Password-Strength-Validator
python3 -m http.server 8000     # then open http://localhost:8000
```

---

More of my work, including AI/ML projects, is on [my portfolio](https://yashlohiya11.github.io).
