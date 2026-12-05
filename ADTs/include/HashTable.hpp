#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "ADTIndex.hpp"
#include "Book.hpp"
/**
 * @brief A hash table implementation for storing books and their information.
 * The table is responsible for managing collisions using open addressing and
 * linear probing. It also provides methods for inserting, finding, and removing
 * books, as well as loading and saving the dictionary from/to a CSV file. The
 * table automatically resizes when the load factor exceeds a predefined
 * threshold.
 */
#define HASHTABLE(return)     \
  template <typename KeyType> \
  return HashTable<KeyType>

template <typename KeyType>
struct HashEntry {
  KeyType key;
  std::vector<std::size_t> bookIDs;
};
template <typename KeyType>
class HashTable : public ADTIndex<KeyType> {
  /// @brief The maximum load factor before resizing the table.
  static constexpr double MAX_LOAD_FACTOR = 0.7;
  /// @brief The factor by which to increase the table size when resizing.
  static constexpr double REBUILD_FACTOR = 1.5;

 public:
  /// @brief Default constuctor.
  HashTable() noexcept;
  /// @brief A constructor that allocates @param c
  HashTable(std::size_t c) noexcept;
  /// @brief @return the current load factor of the table.
  double getLF() const;
  /// @brief insert @param key to the table
  void insert(const KeyType& key, std::size_t bookID) override;
  HashEntry<KeyType>* find(const KeyType& key);
  void remove(const KeyType& key);
  void remove(const KeyType& key, std::size_t bookID) override;
  /// @brief @return the table size.
  std::size_t capacity() const;
  /// @brief @return number of occupied elements in the table.
  std::size_t occupied() const;
  /// @brief takes @param factor and returns the prime new capacity.
  std::size_t getPrimeCap(double factor) const;
  /// @brief prints the table statistics.
  void printStats() const;
  /// @brief prints the table contents.
  void printTable() const;
  virtual bool search(const KeyType& key,
                      std::vector<std::size_t>* results = nullptr) override;
  IndexType getType() const override { return IndexType::Hash; }

 private:
  /// @brief Takes the @param key, @param bookID, and @param attempt @return
  /// computes the hash.
  std::size_t hash(const KeyType& key, std::size_t attempt = 0) const;
  /// @brief rebuilds the table with a new @param c capacity.
  void rebuild(std::size_t c);
  /// @brief check if @param n is a prime number.
  bool isPrime(std::size_t n) const;
  /// @brief find the next prime after @param n.
  std::size_t nextPrime(std::size_t n) const;

 private:
  std::size_t m_occupied{0};  ///< number of occupied elements in the table.
  std::size_t m_totalProbes{
      0};  ///< total number of probes made during searches.
  std::size_t m_maxProbes{
      0};  ///< maximum number of probes made during a single search.
  std::size_t m_searches{0};  ///< total number of searches made.
  std::size_t m_totalCollisions{
      0};  ///< total number of collisions that occurred during insertions.
  std::vector<std::optional<HashEntry<KeyType>>>
      m_table{};  ///< the hash table itself, storing optional HashEntry
                  ///< objects.
};