// Run with: node --test
const test = require("node:test");
const assert = require("node:assert/strict");
const { checkPassword, formatDuration, LEVELS } = require("../js/strength.js");

const level = (pw) => checkPassword(pw).level?.label;

test("common passwords stay weak however they are dressed up", () => {
  for (const pw of ["password", "Password123!", "P@ssw0rd2026!", "Welcome@2026", "Admin@1234", "Qwerty@1234", "dr0wssap", "iloveyou2"])
    assert.equal(level(pw), "Weak", pw);
});

test("names and places with a year or number stay weak", () => {
  for (const pw of ["Yash@12345", "Vellore@2026", "India@123", "15081999", "Tr0ub4dor&3"]) assert.equal(level(pw), "Weak", pw);
});

test("sequences and repeats stay weak", () => {
  for (const pw of ["abcdefgh", "9876543210", "aaaaaaaa", "abcabcabc", "!QAZ2wsx", "zxcvbnm,./"]) assert.equal(level(pw), "Weak", pw);
});

test("random passwords get stronger with length", () => {
  const random = "x7#Kp2!vQ9zL";
  const order = [6, 8, 10, 12].map((n) => checkPassword(random.slice(0, n)).score);
  assert.deepEqual(order, [...order].sort());
  assert.equal(level(random), "Excellent");
});

test("a passphrase of four words beats a short complex password", () => {
  assert.equal(level("mango river cobalt seventeen"), "Good");
  assert.ok(checkPassword("correct horse battery staple").score > checkPassword("Tr0ub4dor&3").score);
});

test("the checklist reports what is wrong", () => {
  const { rules } = checkPassword("Password123!");
  assert.equal(rules.common, false);
  assert.equal(rules.pattern, false);
  assert.equal(rules.symbol, true);
  assert.deepEqual(Object.values(checkPassword("x7#Kp2!vQ9zL").rules), [true, true, true, true, true, true]);
});

test("the pieces always add back up to the password", () => {
  for (const pw of ["Password123!", "k3$Vq9!z", "MyDogBruno2019", "a", "पासवर्ड123"])
    assert.equal(checkPassword(pw).pieces.map((p) => p.text).join(""), pw);
});

test("empty input has no level, and long input stays quick", () => {
  assert.equal(checkPassword("").level, null);
  const start = Date.now();
  checkPassword("x7#Kp2!vQ9zL".repeat(40));
  assert.ok(Date.now() - start < 500);
});

test("times read naturally", () => {
  assert.equal(formatDuration(0.2), "less than a second");
  assert.equal(formatDuration(1), "1 second");
  assert.equal(formatDuration(7200), "2 hours");
  assert.equal(formatDuration(365 * 86400 * 1234), "1,234 years");
  assert.equal(formatDuration(1e30), "more than a million years");
});

test("levels run from Weak to Excellent", () => {
  assert.deepEqual(LEVELS.map((l) => l.label), ["Weak", "Fair", "Good", "Strong", "Excellent"]);
});
