// A small sample of frequently leaked / breached passwords, lowercased.
// This is intentionally not exhaustive — it's a fast client-side sanity
// check, not a substitute for a real breach-database lookup (e.g. HIBP's
// k-anonymity API) in a production system.
const COMMON_PASSWORDS = new Set([
  "123456", "123456789", "qwerty", "password", "12345",
  "12345678", "111111", "1234567", "123123", "qwerty123",
  "1q2w3e4r", "1234567890", "0", "abc123", "654321",
  "555555", "letmein", "1qaz2wsx", "dragon", "master",
  "monkey", "111111111", "iloveyou", "sunshine", "princess",
  "admin", "welcome", "666666", "photoshop", "1234",
  "12345678910", "password1", "123321", "shadow", "superman",
  "qazwsx", "michael", "football", "baseball", "trustno1",
  "hello", "freedom", "whatever", "qwertyuiop", "passw0rd",
  "starwars", "jennifer", "hunter", "buster", "soccer",
  "hockey", "killer", "george", "andrew", "charlie",
  "asshole", "fuckyou", "mustang", "batman", "test",
  "access", "yankees", "987654321", "flower", "hottie",
  "loveme", "jordan23", "harley", "ranger", "daniel",
]);
