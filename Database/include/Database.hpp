#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Book.hpp"
#include "IIndex.hpp"
#include "QueryProcessor.hpp"
class Database {
 public:
  Database() = default;
  ~Database() = default;
  bool load(const std::string& filename);

  // index creator/remover
  bool createIndex(const std::string& field, IndexType type);
  bool removeIndex(const std::string& field);
  // abstract search methods, will use index if available, otherwise will search
  // the vector
  template <typename T>
  std::vector<Book> search(const std::string& field, const T& value);
  template <typename T>
  std::vector<Book> search(const std::string& field, T minValue, T maxValue);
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
  bool updateBook(std::size_t id, Book updatedBook);

  // save into json file
  bool save(const std::string& filename) const;

  // excute commands
  void executeCommand(const std::string& command);
  // execute query from string
  void executeQuery(const QueryParser& parser);

 private:
  std::vector<Book> books;

  // holds all the indcies using the common interface
  std::vector<std::unique_ptr<IIndex>> indexes;

  std::size_t nextID{1};
};
