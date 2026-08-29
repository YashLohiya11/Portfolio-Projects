#ifndef HASH_MAP_HPP
#define HASH_MAP_HPP

#include <vector>
#include <list>
#include <functional>
#include <stdexcept>
#include <utility>

// ============================================================
// HashMap<K, V> - Hash table with separate chaining
// Auto-resizes (doubles) when load factor exceeds 0.75
// Average O(1) insert / find / erase
// ============================================================
template <typename K, typename V, typename Hash = std::hash<K>>
class HashMap {
private:
    using Bucket = std::list<std::pair<K, V>>;

    std::vector<Bucket> buckets;
    size_t count;
    static constexpr double MAX_LOAD_FACTOR = 0.75;

    size_t bucketIndex(const K& key, size_t bucketCount) const {
        return Hash{}(key) % bucketCount;
    }

    void rehash() {
        size_t newCapacity = buckets.size() * 2;
        std::vector<Bucket> newBuckets(newCapacity);
        for (auto& bucket : buckets) {
            for (auto& kv : bucket) {
                size_t idx = bucketIndex(kv.first, newCapacity);
                newBuckets[idx].push_back(std::move(kv));
            }
        }
        buckets = std::move(newBuckets);
    }

public:
    explicit HashMap(size_t initialCapacity = 16) : buckets(initialCapacity), count(0) {}

    void insert(const K& key, const V& value) {
        double loadFactor = static_cast<double>(count + 1) / buckets.size();
        if (loadFactor > MAX_LOAD_FACTOR) rehash();

        size_t idx = bucketIndex(key, buckets.size());
        for (auto& kv : buckets[idx]) {
            if (kv.first == key) {
                kv.second = value; // update existing
                return;
            }
        }
        buckets[idx].emplace_back(key, value);
        ++count;
    }

    // alias many users expect
    void put(const K& key, const V& value) { insert(key, value); }

    bool find(const K& key, V& outValue) const {
        size_t idx = bucketIndex(key, buckets.size());
        for (const auto& kv : buckets[idx]) {
            if (kv.first == key) {
                outValue = kv.second;
                return true;
            }
        }
        return false;
    }

    bool contains(const K& key) const {
        size_t idx = bucketIndex(key, buckets.size());
        for (const auto& kv : buckets[idx])
            if (kv.first == key) return true;
        return false;
    }

    V& operator[](const K& key) {
        double loadFactor = static_cast<double>(count + 1) / buckets.size();
        if (loadFactor > MAX_LOAD_FACTOR) rehash();

        size_t idx = bucketIndex(key, buckets.size());
        for (auto& kv : buckets[idx])
            if (kv.first == key) return kv.second;

        buckets[idx].emplace_back(key, V{});
        ++count;
        return buckets[idx].back().second;
    }

    bool erase(const K& key) {
        size_t idx = bucketIndex(key, buckets.size());
        auto& bucket = buckets[idx];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                --count;
                return true;
            }
        }
        return false;
    }

    size_t size() const { return count; }
    bool empty() const { return count == 0; }
    size_t bucketCount() const { return buckets.size(); }

    std::vector<std::pair<K, V>> items() const {
        std::vector<std::pair<K, V>> out;
        out.reserve(count);
        for (const auto& bucket : buckets)
            for (const auto& kv : bucket)
                out.push_back(kv);
        return out;
    }
};

#endif // HASH_MAP_HPP
