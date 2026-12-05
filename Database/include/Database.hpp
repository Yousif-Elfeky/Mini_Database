#pragma once

#include <string>
#include <vector>

#include "AVL.hpp"
#include "Book.hpp"
#include "HashTable.hpp"

class Database {
 public:
  bool load(const std::string& filename);

  std::vector<Book> findByAuthor(const std::string& author);
  std::vector<Book> findByCategory(const std::string& category);
  std::vector<Book> findByYear(int year);
  std::vector<Book> findByYearRange(int minYear, int maxYear);

 private:
  std::vector<Book> books;

  HashTable<std::string> authorIndex;
  HashTable<std::string> categoryIndex;
  AVLTree<int> yearIndex;
  AVLTree<double> ratingIndex;
};