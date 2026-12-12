#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

std::size_t polyHash(const std::string& key) {
  std::size_t h = 0;
  for (char c : key) h = 31*h + static_cast<unsigned char>(c);
  return h;
}

class HashMap {
  using Entry = std::pair<std::string, int>;
  std::vector<std::vector<Entry>> buckets_;
  int size_ = 0;

 public:
  HashMap() : buckets_(8) {}

  void put(const std::string& key, int value) {
    auto& chain = buckets_[bucketOf(key)];

    for (auto& [entryKey, entryValue] : chain) {
      if (entryKey == key) {
        entryValue = value;
        return;
      }
    }

    chain.push_back({key, value}); size_++;

    if (size_ > 0.75 * bucketCount()) {
      rehash();
    }

    
  }
  bool get(const std::string& key, int& out) const {
    const auto& chain = buckets_[bucketOf(key)];

    for (auto& [entryKey, entryValue] : chain)
      if (entryKey == key) {
        out = entryValue;
        return true;
      }

    return false;
  }
  
  bool contains(const std::string& key) const {
    const auto& chain = buckets_[bucketOf(key)];

    for (auto& [entryKey, entryValue] : chain)
      if (entryKey == key) return true;

    return false;
  }
  
  bool erase(const std::string& key) {
    auto& chain = buckets_[bucketOf(key)];
    int last_idx = chain.size() - 1;

    int i{};
    for (auto& entry : chain) {
      if (entry.first == key) {
        std::swap(chain[i], chain[last_idx]);
        chain.pop_back();
        --size_;
        return true;
      }
      ++i;
    }

    return false;
  }
  
  int size() const { return size_; }
  
  int bucketCount() const { return static_cast<int>(buckets_.size()); }
  
  double loadFactor() const {
    return static_cast<double>(size_) / bucketCount();
  }
  int bucketOf(const std::string& key) const {
    return polyHash(key) % bucketCount();
  }

 private:
  void rehash() {
    auto oldBuckets = std::move(buckets_);

    buckets_.assign(std::max<size_t>(1, oldBuckets.size() * 2), {});

    for (auto& chain : oldBuckets)
      for (auto& entry : chain)
        buckets_[bucketOf(entry.first)].push_back(std::move(entry));
  }

};
