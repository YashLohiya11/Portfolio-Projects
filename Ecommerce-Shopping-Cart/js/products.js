// Product catalog for the Fieldstore demo.
// In a real app this would come from an API — kept static here so the
// project runs standalone with no backend.
const PRODUCTS = [
  {
    id: "p1",
    name: "Canvas Field Tote",
    price: 48.0,
    tag: "Bestseller",
    blurb: "Waxed canvas, brass hardware, holds a day's worth of gear.",
  },
  {
    id: "p2",
    name: "Insulated Steel Bottle",
    price: 26.0,
    tag: "Restocked",
    blurb: "600ml, keeps cold drinks cold for 24 hours.",
  },
  {
    id: "p3",
    name: "Merino Travel Socks (2-pack)",
    price: 18.0,
    tag: null,
    blurb: "Odor-resistant merino wool, cushioned heel.",
  },
  {
    id: "p4",
    name: "Compact Rain Shell",
    price: 89.0,
    tag: "New",
    blurb: "Packable, seam-sealed, fits in its own chest pocket.",
  },
  {
    id: "p5",
    name: "Leather Cable Roll",
    price: 22.0,
    tag: null,
    blurb: "Full-grain leather, keeps cables and chargers untangled.",
  },
  {
    id: "p6",
    name: "Enamel Camp Mug",
    price: 14.0,
    tag: null,
    blurb: "12oz, rolled rim, doesn't burn your lips on the trail.",
  },
];

// Volume discount tiers applied per line item (same product, higher qty).
// e.g. buy 3+ of one item -> 10% off that line, 5+ -> 15% off that line.
const VOLUME_DISCOUNT_TIERS = [
  { minQty: 5, rate: 0.15 },
  { minQty: 3, rate: 0.10 },
];

const FREE_SHIPPING_THRESHOLD = 75.0;
const FLAT_SHIPPING = 6.5;
