#pragma once

#include <cstddef>
#include <vector>

#include "IIndex.hpp"

template <typename KeyType>
class ADTIndex : public IIndex {
 public:
  virtual ~ADTIndex() = default;

  virtual void insert(const KeyType& key, std::size_t ID) = 0;
  virtual void remove(const KeyType& key, std::size_t ID) = 0;
  virtual bool search(const KeyType& key,
                      std::vector<std::size_t>* results = nullptr) = 0;

  virtual bool searchRange(const KeyType&, const KeyType&,
                           std::vector<std::size_t>*) {
    return false;
  }
};