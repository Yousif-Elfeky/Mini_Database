#include "HashTable.hpp"

#include <print>
#include <type_traits>

HASHTABLE()::HashTable() noexcept { m_table.resize(10); }

HASHTABLE()::HashTable(std::size_t c) noexcept { m_table.resize(c); }

HASHTABLE(double)::getLF() const {
  return static_cast<double>(occupied()) / capacity();
}

HASHTABLE(std::size_t)::capacity() const { return m_table.size(); }

HASHTABLE(std::size_t)::occupied() const { return m_occupied; }

HASHTABLE(std::size_t)::hash(const KeyType& key, std::size_t attempt) const {
  std::size_t h_key{0};

  if constexpr (std::is_same_v<KeyType, std::string>) {
    for (char c : key) {
      h_key = (h_key * 31 + static_cast<unsigned char>(c)) % capacity();
    }
  } else {
    h_key = static_cast<std::size_t>(key) % capacity();
  }

  return (h_key + attempt) % capacity();
}
HASHTABLE(void)::insert(const KeyType& k, std::size_t bookID) {
  if (static_cast<double>(m_occupied + 1) / capacity() > MAX_LOAD_FACTOR) {
    rebuild(getPrimeCap(REBUILD_FACTOR));
  }
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(k, attempt);

    if (m_table.at(idx).has_value()) {
      if (m_table.at(idx)->key == k) {
        m_table.at(idx)->bookIDs.push_back(bookID);
        return;
      }
      ++m_totalCollisions;
      continue;
    }
    m_table.at(idx).emplace(HashEntry<KeyType>{k, {bookID}});
    ++m_occupied;
    return;
  }
  rebuild(getPrimeCap(REBUILD_FACTOR));
  insert(k, bookID);
}
HASHTABLE(HashEntry<KeyType>*)::find(const KeyType& s) {
  std::size_t probes{0};
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    ++probes;
    std::size_t idx = hash(s, attempt);
    if (!m_table.at(idx).has_value()) {
      break;
    }
    if ((*m_table.at(idx)).key == s) {
      m_totalProbes += probes;
      m_maxProbes = std::max(m_maxProbes, probes);
      ++m_searches;
      return &m_table.at(idx).value();
    }
  }
  m_totalProbes += probes;
  m_maxProbes = std::max(m_maxProbes, probes);
  ++m_searches;
  return nullptr;
}
HASHTABLE(void)::remove(const KeyType& s) {
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(s, attempt);
    if (!m_table.at(idx).has_value()) {
      return;
    }
    if (m_table.at(idx)->key == s) {
      m_table.at(idx).reset();
      --m_occupied;

      rebuild(capacity());
    }
  }
}
HASHTABLE(void)::remove(const KeyType& key, std::size_t bookID) {
  for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
    std::size_t idx = hash(key, attempt);
    if (!m_table.at(idx).has_value()) {
      return;
    }
    if (m_table.at(idx)->key == key) {
      std::vector<std::size_t>& ids = m_table.at(idx)->bookIDs;
      auto it = std::find(ids.begin(), ids.end(), bookID);
      if (it == ids.end()) {
        return;
      }
      ids.erase(it);
      if (ids.empty()) --m_occupied;

      rebuild(capacity());
    }
  }
}

HASHTABLE(void)::rebuild(std::size_t c) {
  auto tmp_table = std::move(m_table);
  m_table.clear();
  m_table.resize(c);
  m_occupied = 0;
  for (auto& entry : tmp_table) {
    if (!entry.has_value()) continue;
    for (std::size_t attempt{0}; attempt < capacity(); ++attempt) {
      std::size_t idx = hash(entry->key, attempt);
      if (!m_table.at(idx).has_value()) {
        m_table.at(idx) = std::move(entry);
        ++m_occupied;
        break;
      }
    }
  }
}
HASHTABLE(bool)::isPrime(std::size_t n) const {
  // using the 6k ± 1 optimization
  if (n <= 1) return false;
  if (n <= 3) return true;
  // remove multiples of 2, 3
  if (n % 2 == 0 || n % 3 == 0) return false;

  // Check divisors up to the square root of n
  for (std::size_t i = 5; i <= n / i; i += 6) {
    if (n % i == 0 || n % (i + 2) == 0) {
      return false;
    }
  }

  return true;
}
HASHTABLE(std::size_t)::nextPrime(std::size_t n) const {
  while (!isPrime(n)) {
    ++n;
  }
  return n;
}
HASHTABLE(std::size_t)::getPrimeCap(double factor) const {
  return nextPrime(static_cast<std::size_t>(factor * capacity()));
}
HASHTABLE(void)::printStats() const {
  double avgProbes =
      m_searches ? static_cast<double>(m_totalProbes) / m_searches : 0.0;

  std::println("\n========== HASH TABLE STATISTICS ==========");
  std::println(" Number of entries : {}", m_occupied);
  std::println(" Table capacity  : {}", capacity());
  std::println(" Load factor     : {:.2f}% ", getLF() * 100);
  std::println(" Total collisions: {}", m_totalCollisions);
  std::println(" Total searches  : {}", m_searches);
  std::println(" Average probes  : {:.2f}", avgProbes);
  std::println(" Maximum probes  : {}", m_maxProbes);
  std::println("============================================\n");
}
HASHTABLE(void)::printTable() const {
  constexpr int indexWidth = 8;
  constexpr int keyWidth = 25;
  constexpr int idsWidth = 12;

  const std::string separator = "+" + std::string(indexWidth, '-') + "+" +
                                std::string(keyWidth, '-') + "+" +
                                std::string(idsWidth, '-') + "+";

  std::println("\n{}", separator);
  std::println("|{:^{}}|{:^{}}|{:^{}}|", "INDEX", indexWidth, "KEY", keyWidth,
               "IDS", idsWidth);
  std::println("{}", separator);

  for (std::size_t i = 0; i < capacity(); ++i) {
    if (m_table[i].has_value()) {
      // allign keys to the left
      std::println("|{:^{}}|{:<{}}|{:^{}}|", i, indexWidth, m_table[i]->key,
                   keyWidth, m_table[i]->bookIDs.size(), idsWidth);
    } else {
      // allign [EMPTY] to the center
      std::println("|{:^{}}|{:^{}}|{:^{}}|", i, indexWidth, "[EMPTY]", keyWidth,
                   "-", idsWidth);
    }
  }
  std::println("{}", separator);
  std::println(" Occupied: {} / {}", m_occupied, capacity());
  std::println("");
}

HASHTABLE(bool)::search(const KeyType& key, std::vector<std::size_t>* results) {
  auto* entry = find(key);

  if (!entry) return false;

  if (results) {
    *results = entry->bookIDs;
  }

  return true;
}
template class HashTable<std::string>;