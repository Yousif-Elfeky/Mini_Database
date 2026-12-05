#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "ADTIndex.hpp"
#include "AVL.hpp"
#include "Book.hpp"
#include "HashTable.hpp"
class Database {
 public:
  using StringIndex = std::unique_ptr<ADTIndex<std::string>>;
  using IntIndex = std::unique_ptr<ADTIndex<int>>;
  using DoubleIndex = std::unique_ptr<ADTIndex<double>>;

  bool load(const std::string& filename);

  // index creator/remover
  bool createIndex(const std::string& field, IndexType type);
  bool removeIndex(const std::string& field);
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

  // holds all the indcies using the common interface
  std::map<std::string, StringIndex> stringIndexes;
  std::map<std::string, IntIndex> intIndexes;
  std::map<std::string, DoubleIndex> doubleIndexes;

  std::size_t nextID{1};
};
