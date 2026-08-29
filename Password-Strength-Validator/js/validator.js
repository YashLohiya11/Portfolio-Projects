// ============================================================
// Passcheck — real-time password strength validator
// Pure client-side. Scores against actual cracking behavior:
// character-set entropy, common-password lists, and
// repeated/sequential patterns — not just "is it long enough".
// ============================================================

const els = {
  input: document.getElementById("password"),
  toggleBtn: document.getElementById("toggleVisibility"),
  eyeIcon: document.getElementById("eyeIcon"),
  meterFill: document.getElementById("meterFill"),
  strengthLabel: document.getElementById("strengthLabel"),
  scoreText: document.getElementById("scoreText"),
  crackTime: document.getElementById("crackTime"),
  rules: document.querySelectorAll(".rule"),
};

const SEQUENCES = [
  "abcdefghijklmnopqrstuvwxyz",
  "0123456789",
  "qwertyuiop",
  "asdfghjkl",
  "zxcvbnm",
];

// ---- Rule checks ------------------------------------------------

function hasRepeatedRun(pw, minRun = 3) {
  let run = 1;
  for (let i = 1; i < pw.length; i++) {
    run = pw[i] === pw[i - 1] ? run + 1 : 1;
    if (run >= minRun) return true;
  }
  return false;
}

function hasSequentialRun(pw, minRun = 4) {
  const lower = pw.toLowerCase();
  for (const seq of SEQUENCES) {
    for (let i = 0; i <= seq.length - minRun; i++) {
      const forward = seq.slice(i, i + minRun);
      const backward = [...forward].reverse().join("");
      if (lower.includes(forward) || lower.includes(backward)) return true;
    }
  }
  return false;
}

function checkRules(pw) {
  return {
    length: pw.length >= 8,
    lower: /[a-z]/.test(pw),
    upper: /[A-Z]/.test(pw),
    number: /[0-9]/.test(pw),
    symbol: /[^A-Za-z0-9]/.test(pw),
    common: pw.length > 0 && !COMMON_PASSWORDS.has(pw.toLowerCase()),
    repeat: pw.length > 0 && !hasRepeatedRun(pw) && !hasSequentialRun(pw),
  };
}

// ---- Entropy & crack-time estimate ------------------------------------------------

// Estimate the character pool size implied by which classes are present.
function poolSize(rules) {
  let pool = 0;
  if (rules.lower) pool += 26;
  if (rules.upper) pool += 26;
  if (rules.number) pool += 10;
  if (rules.symbol) pool += 32;
  return pool || 1;
}

// bits of entropy ~= length * log2(pool). This is an upper-bound estimate
// (real passwords are less random than this implies), which is why the
// "not a common password" and "no repeated/sequential runs" rules exist
// as separate checks rather than folding into entropy alone.
function entropyBits(pw, rules) {
  if (pw.length === 0) return 0;
  return pw.length * Math.log2(poolSize(rules));
}

// Guesses-per-second assumption: a fast offline attack against a weakly
// hashed credential (illustrative, not tuned to any specific hash algorithm).
const GUESSES_PER_SECOND = 1e10;

function estimateCrackTime(pw, rules) {
  if (pw.length === 0) return null;
  if (!rules.common) return { seconds: 0.001, label: "instantly (it's a known leaked password)" };

  const bits = entropyBits(pw, rules);
  const combinations = Math.pow(2, bits);
  const seconds = combinations / 2 / GUESSES_PER_SECOND; // average case = half the space

  return { seconds, label: formatDuration(seconds) };
}

function formatDuration(seconds) {
  if (seconds < 1) return "instantly";
  const units = [
    ["century", 60 * 60 * 24 * 365 * 100],
    ["year", 60 * 60 * 24 * 365],
    ["day", 60 * 60 * 24],
    ["hour", 60 * 60],
    ["minute", 60],
    ["second", 1],
  ];
  for (const [name, unitSeconds] of units) {
    const value = seconds / unitSeconds;
    if (value >= 1) {
      const rounded = value >= 100 ? Math.round(value) : Math.round(value * 10) / 10;
      return `${rounded.toLocaleString()} ${name}${rounded === 1 ? "" : "s"}`;
    }
  }
  return "instantly";
}

// ---- Scoring (0-4) ------------------------------------------------

const LEVELS = [
  { key: "empty", label: "Enter a password", className: "" },
  { key: "weak", label: "Weak", className: "is-weak" },
  { key: "fair", label: "Fair", className: "is-fair" },
  { key: "good", label: "Good", className: "is-good" },
  { key: "strong", label: "Strong", className: "is-strong" },
  { key: "excellent", label: "Excellent", className: "is-excellent" },
];

function computeScore(pw, rules) {
  if (pw.length === 0) return 0;

  // A known-leaked password is capped at "weak" no matter what else is true.
  if (!rules.common) return 1;

  const passedCount = Object.values(rules).filter(Boolean).length; // out of 7
  const bits = entropyBits(pw, rules);

  let score = 1; // at least "weak" once non-empty
  if (passedCount >= 4 && bits >= 28) score = 2; // fair
  if (passedCount >= 5 && bits >= 40) score = 3; // good
  if (passedCount >= 6 && bits >= 60) score = 4; // strong
  if (passedCount === 7 && bits >= 80) score = 5; // excellent

  return score;
}

// ---- Rendering ------------------------------------------------

function render() {
  const pw = els.input.value;
  const rules = checkRules(pw);
  const score = computeScore(pw, rules);
  const level = LEVELS[score];

  // Meter fill + color
  const pct = (score / 5) * 100;
  els.meterFill.style.width = `${pct}%`;
  els.meterFill.className = `meter__fill ${level.className}`;

  els.strengthLabel.textContent = level.label;
  els.strengthLabel.className = `meter__label ${level.className}`;
  els.scoreText.textContent = pw.length > 0 ? `${score}/5` : "";

  // Rule checklist
  els.rules.forEach((li) => {
    const key = li.dataset.rule;
    const passed = rules[key];
    li.classList.toggle("is-pass", pw.length > 0 && passed);
    li.classList.toggle("is-fail", pw.length > 0 && !passed);
  });

  // Crack time
  const crack = estimateCrackTime(pw, rules);
  els.crackTime.textContent = crack
    ? `Estimated time to crack (offline attack): ${crack.label}`
    : "";
}

// ---- Visibility toggle ------------------------------------------------

const EYE_OPEN =
  '<path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7-11-7-11-7z" stroke-linecap="round" stroke-linejoin="round"/><circle cx="12" cy="12" r="3"/>';
const EYE_CLOSED =
  '<path d="M3 3l18 18M10.6 10.6a3 3 0 004.24 4.24M9.9 4.24A11 11 0 0112 4c7 0 11 7 11 7a13.4 13.4 0 01-3.15 3.94M6.1 6.1A13.4 13.4 0 001 12s4 7 11 7a10.9 10.9 0 004.9-1.15" stroke-linecap="round" stroke-linejoin="round"/>';

els.toggleBtn.addEventListener("click", () => {
  const isPassword = els.input.type === "password";
  els.input.type = isPassword ? "text" : "password";
  els.eyeIcon.innerHTML = isPassword ? EYE_CLOSED : EYE_OPEN;
  els.toggleBtn.setAttribute("aria-label", isPassword ? "Hide password" : "Show password");
});

// ---- Init ------------------------------------------------

els.input.addEventListener("input", render);
render();
