// ============================================================
// Fieldstore Cart — vanilla JS, no framework, no build step.
// State lives in `cart` (a Map of productId -> quantity) and every
// mutation runs through setQuantity(), which re-renders the DOM and
// persists to localStorage so the cart survives a page refresh.
// ============================================================

const cart = new Map(); // productId -> quantity

const els = {
  grid: document.getElementById("productGrid"),
  cartItems: document.getElementById("cartItems"),
  cartItemsList: document.getElementById("cartItemsList"),
  cartEmpty: document.getElementById("cartEmpty"),
  cartCount: document.getElementById("cartCount"),
  subtotal: document.getElementById("subtotal"),
  discountRow: document.getElementById("discountRow"),
  discountLabel: document.getElementById("discountLabel"),
  discountAmount: document.getElementById("discountAmount"),
  shipping: document.getElementById("shipping"),
  shippingNote: document.getElementById("shippingNote"),
  total: document.getElementById("total"),
  checkoutBtn: document.getElementById("checkoutBtn"),
  cartPanel: document.getElementById("cartPanel"),
  cartToggle: document.getElementById("cartToggle"),
  cartClose: document.getElementById("cartClose"),
  scrim: document.getElementById("scrim"),
  toast: document.getElementById("toast"),
};

const money = (n) => `$${n.toFixed(2)}`;

function findProduct(id) {
  return PRODUCTS.find((p) => p.id === id);
}

// ---- Pricing ------------------------------------------------

function lineDiscountRate(qty) {
  const tier = VOLUME_DISCOUNT_TIERS.find((t) => qty >= t.minQty);
  return tier ? tier.rate : 0;
}

function computeTotals() {
  let subtotal = 0;
  let discount = 0;

  for (const [id, qty] of cart.entries()) {
    const product = findProduct(id);
    const lineBase = product.price * qty;
    const rate = lineDiscountRate(qty);
    subtotal += lineBase;
    discount += lineBase * rate;
  }

  const discountedSubtotal = subtotal - discount;
  const itemCount = [...cart.values()].reduce((a, b) => a + b, 0);
  const shipping =
    itemCount === 0 || discountedSubtotal >= FREE_SHIPPING_THRESHOLD
      ? 0
      : FLAT_SHIPPING;
  const total = discountedSubtotal + shipping;

  return { subtotal, discount, shipping, total, itemCount };
}

// ---- Rendering ------------------------------------------------

function renderProducts() {
  els.grid.innerHTML = PRODUCTS.map((p) => {
    const qty = cart.get(p.id) || 0;
    return `
      <article class="card">
        ${p.tag ? `<span class="card__tag">${p.tag}</span>` : ""}
        <div class="card__art" aria-hidden="true">${initials(p.name)}</div>
        <div class="card__body">
          <h3 class="card__name">${p.name}</h3>
          <p class="card__blurb">${p.blurb}</p>
          <div class="card__foot">
            <span class="card__price">${money(p.price)}</span>
            ${
              qty > 0
                ? `<div class="qty-control" data-id="${p.id}">
                     <button class="qty-btn" data-action="dec" aria-label="Decrease quantity">&minus;</button>
                     <span class="qty-value">${qty}</span>
                     <button class="qty-btn" data-action="inc" aria-label="Increase quantity">+</button>
                   </div>`
                : `<button class="add-btn" data-id="${p.id}">Add to cart</button>`
            }
          </div>
        </div>
      </article>`;
  }).join("");
}

function initials(name) {
  return name
    .split(" ")
    .map((w) => w[0])
    .slice(0, 2)
    .join("")
    .toUpperCase();
}

function renderCart() {
  const { subtotal, discount, shipping, total, itemCount } = computeTotals();

  els.cartCount.textContent = itemCount;
  els.cartCount.classList.toggle("is-visible", itemCount > 0);

  if (cart.size === 0) {
    els.cartItemsList.innerHTML = "";
    els.cartEmpty.hidden = false;
    els.checkoutBtn.disabled = true;
  } else {
    els.cartEmpty.hidden = true;
    els.checkoutBtn.disabled = false;
    els.cartItemsList.innerHTML = [...cart.entries()]
      .map(([id, qty]) => {
        const p = findProduct(id);
        const rate = lineDiscountRate(qty);
        const lineTotal = p.price * qty * (1 - rate);
        return `
          <div class="cart-item" data-id="${id}">
            <div class="cart-item__art" aria-hidden="true">${initials(p.name)}</div>
            <div class="cart-item__info">
              <p class="cart-item__name">${p.name}</p>
              <p class="cart-item__price">${money(p.price)} each${
                rate > 0 ? ` &middot; ${Math.round(rate * 100)}% off applied` : ""
              }</p>
              <div class="qty-control qty-control--sm">
                <button class="qty-btn" data-action="dec" aria-label="Decrease quantity">&minus;</button>
                <span class="qty-value">${qty}</span>
                <button class="qty-btn" data-action="inc" aria-label="Increase quantity">+</button>
              </div>
            </div>
            <div class="cart-item__right">
              <span class="cart-item__total">${money(lineTotal)}</span>
              <button class="remove-btn" data-action="remove" aria-label="Remove item">Remove</button>
            </div>
          </div>`;
      })
      .join("");
  }

  els.subtotal.textContent = money(subtotal);

  if (discount > 0) {
    els.discountRow.hidden = false;
    els.discountAmount.textContent = `\u2212${money(discount)}`;
  } else {
    els.discountRow.hidden = true;
  }

  els.shipping.textContent = shipping === 0 ? "Free" : money(shipping);

  if (itemCount === 0) {
    els.shippingNote.textContent = "";
  } else if (shipping === 0) {
    els.shippingNote.textContent = "You unlocked free shipping.";
  } else {
    const remaining = FREE_SHIPPING_THRESHOLD - (subtotal - discount);
    els.shippingNote.textContent = `Add ${money(remaining)} more for free shipping.`;
  }

  els.total.textContent = money(total);
}

function render() {
  renderProducts();
  renderCart();
  saveCart();
}

// ---- Mutations ------------------------------------------------

function setQuantity(id, qty) {
  if (qty <= 0) {
    cart.delete(id);
  } else {
    cart.set(id, qty);
  }
  render();
}

function addToCart(id) {
  const current = cart.get(id) || 0;
  setQuantity(id, current + 1);
  showToast(`Added ${findProduct(id).name}`);
  openCart();
}

// ---- Persistence ------------------------------------------------

function saveCart() {
  try {
    localStorage.setItem("fieldstore_cart", JSON.stringify([...cart.entries()]));
  } catch (e) {
    // localStorage unavailable (e.g. private browsing) — fail silently,
    // the cart still works for the session.
  }
}

function loadCart() {
  try {
    const raw = localStorage.getItem("fieldstore_cart");
    if (!raw) return;
    const entries = JSON.parse(raw);
    for (const [id, qty] of entries) {
      if (findProduct(id) && qty > 0) cart.set(id, qty);
    }
  } catch (e) {
    // ignore corrupted/unavailable storage
  }
}

// ---- UI chrome (panel open/close, toast) ------------------------

function openCart() {
  els.cartPanel.classList.add("is-open");
  els.scrim.classList.add("is-visible");
}

function closeCart() {
  els.cartPanel.classList.remove("is-open");
  els.scrim.classList.remove("is-visible");
}

let toastTimer = null;
function showToast(msg) {
  els.toast.textContent = msg;
  els.toast.classList.add("is-visible");
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => els.toast.classList.remove("is-visible"), 1800);
}

// ---- Event delegation ------------------------------------------------

els.grid.addEventListener("click", (e) => {
  const addBtn = e.target.closest(".add-btn");
  if (addBtn) {
    addToCart(addBtn.dataset.id);
    return;
  }
  const qtyBtn = e.target.closest(".qty-btn");
  if (qtyBtn) {
    const container = qtyBtn.closest(".qty-control");
    const id = container.dataset.id;
    const current = cart.get(id) || 0;
    setQuantity(id, qtyBtn.dataset.action === "inc" ? current + 1 : current - 1);
  }
});

els.cartItems.addEventListener("click", (e) => {
  const row = e.target.closest(".cart-item");
  if (!row) return;
  const id = row.dataset.id;

  if (e.target.closest(".remove-btn")) {
    setQuantity(id, 0);
    return;
  }
  const qtyBtn = e.target.closest(".qty-btn");
  if (qtyBtn) {
    const current = cart.get(id) || 0;
    setQuantity(id, qtyBtn.dataset.action === "inc" ? current + 1 : current - 1);
  }
});

els.checkoutBtn.addEventListener("click", () => {
  const { total } = computeTotals();
  showToast(`Order placed \u2014 ${money(total)} charged (demo)`);
  cart.clear();
  render();
  closeCart();
});

els.cartToggle.addEventListener("click", openCart);
els.cartClose.addEventListener("click", closeCart);
els.scrim.addEventListener("click", closeCart);
document.addEventListener("keydown", (e) => {
  if (e.key === "Escape") closeCart();
});

// ---- Init ------------------------------------------------

loadCart();
render();
