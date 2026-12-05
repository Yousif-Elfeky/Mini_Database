#pragma once

#include <string>
#include <vector>

#include "AVL.hpp"
#include "Book.hpp"
#include "HashTable.hpp"

class Database {
 public:
  bool load(const std::string& filename);

  // find methods
  std::vector<Book> findByAuthor(const std::string& author);
  std::vector<Book> findByCategory(const std::string& category);
  std::vector<Book> findByYear(int year);
  std::vector<Book> findByYearRange(int minYear, int maxYear);
  std::vector<Book> findByRating(double rating);
  std::vector<Book> findByRatingRange(double ratingMin, double rratingMax);
  std::vector<Book> findByRatingMoreThan(double rating) {
    return findByRatingRange(rating, 10000.);
  };
  std::vector<Book> findByRatingLessThan(double rating) {
    return findByRatingRange(0., rating);
  };

  const Book* getBookByID(std::size_t id) const;
  std::vector<Book> getBooksByIDs(const std::vector<std::size_t>& ids) const;

  // modifcation methods
  bool insertBook(Book book);
  bool removeBook(std::size_t id);
  bool updateBook(std::size_t id, const Book& updatedBook);

  // save into json file
  bool save(const std::string& filename) const;

 private:
  std::vector<Book> books;

  HashTable<std::string> authorIndex;
  HashTable<std::string> categoryIndex;
  AVLTree<int> yearIndex;
  AVLTree<double> ratingIndex;

  std::size_t nextID{1};
};