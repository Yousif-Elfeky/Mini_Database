#pragma once

#include <cstddef>
#include <vector>

enum class IndexType { Hash, AVL };

template <typename KeyType>
class ADTIndex {
 public:
  virtual ~ADTIndex() = default;

  virtual void insert(const KeyType& key, std::size_t ID) = 0;
  virtual void remove(const KeyType& key, std::size_t ID) = 0;
  virtual bool search(const KeyType& key,
                      std::vector<std::size_t>* results = nullptr) = 0;
  virtual IndexType getType() const = 0;
  virtual bool searchRange(KeyType, KeyType, std::vector<std::size_t>*) {
    return false;
  }
};