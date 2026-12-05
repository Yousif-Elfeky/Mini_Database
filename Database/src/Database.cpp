#include "Database.hpp"

#include <stdio.h>

#include <cstdio>
#include <fstream>
#include <nlohmann/json.hpp>
#include <print>
#include <ranges>  // fancy
#include <utility>
#include <vector>

bool Database::createIndex(const std::string& field, IndexType type) {
  if (stringIndexes.contains(field) || intIndexes.contains(field) ||
      doubleIndexes.contains(field))
    return false;
  if (field == "author" || field == "category" || field == "title" ||
      field == "book_id") {
    if (type != IndexType::Hash) return false;

    auto index = std::make_unique<HashTable<std::string>>();

    for (const Book& book : books) {
      if (field == "author")
        index->insert(book.author, book.id);
      else if (field == "category")
        index->insert(book.category, book.id);
      else if (field == "title")
        index->insert(book.title, book.id);
      else
        index->insert(book.bookID, book.id);
    }

    stringIndexes[field] = std::move(index);
    return true;
  } else if (field == "year" || field == "rating") {
    if (type != IndexType::AVL) return false;
    if (field == "year") {
      auto index = std::make_unique<AVLTree<int>>();
      for (const Book& book : books) index->insert(book.year, book.id);
      intIndexes[field] = std::move(index);
      return true;
    } else if (field == "rating") {
      auto index = std::make_unique<AVLTree<double>>();
      for (const Book& book : books) {
        if (book.rating.has_value())
          index->insert(book.rating.value(), book.id);
      }
      doubleIndexes[field] = std::move(index);
      return true;
    }
  }

  return false;
}
bool Database::removeIndex(const std::string& field) {
  bool found = false;
  found |= stringIndexes.erase(field) > 0;
  found |= intIndexes.erase(field) > 0;
  found |= doubleIndexes.erase(field) > 0;
  return found;
}
bool Database::load(const std::string& filename) {
  std::ifstream file(filename);
  if (!file) {
    return false;
  }
  nlohmann::json data;
  try {
    file >> data;
  } catch (const nlohmann::json::exception&) {
    return false;
  }
  if (!data.is_array()) {
    return false;
  }
  nextID = 1;
  for (std::size_t i = 0; i < data.size(); ++i) {
    Book book{data[i]["id"].get<std::size_t>(),
              data[i]["book_id"].get<std::string>(),
              data[i]["title"].get<std::string>(),
              data[i]["author"].get<std::string>(),
              data[i]["category"].get<std::string>(),
              data[i]["year"].get<int>(),
              data[i]["pages"].is_null()
                  ? std::nullopt
                  : std::make_optional(data[i]["pages"].get<int>()),
              data[i]["rating"].is_null()
                  ? std::nullopt
                  : std::make_optional(data[i]["rating"].get<double>()),
              data[i]["rating_count"].is_null()
                  ? std::nullopt
                  : std::make_optional(data[i]["rating_count"].get<int>())};
    nextID = std::max(nextID, book.id + 1);
    books.push_back(book);
  }
  return true;
}
const Book* Database::getBookByID(std::size_t id) const {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return b.id == id; });

  return it != books.end() ? &(*it) : nullptr;
}
std::vector<Book> Database::getBooksByIDs(
    const std::vector<std::size_t>& ids) const {
  auto results =
      ids | std::views::transform([this](std::size_t id) {
        return getBookByID(id);
      }) |
      std::views::filter([](const Book* book) { return book != nullptr; }) |
      std::views::transform([](const Book* book) { return *book; });
  return std::vector<Book>{results.begin(), results.end()};
}
std::vector<Book> Database::findByAuthor(const std::string& author) {
  auto it = stringIndexes.find("author");
  if (it != stringIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->search(author, &ids)) return getBooksByIDs(ids);
    return {};
  }
  // if no index, defualt to search the vector
  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.author == author) results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByCategory(const std::string& category) {
  auto it = stringIndexes.find("category");
  if (it != stringIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->search(category, &ids)) return getBooksByIDs(ids);
    return {};
  }
  // if no index, defualt to search the vector
  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.category == category) results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByYear(int year) {
  auto it = intIndexes.find("year");

  if (it != intIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->search(year, &ids)) return getBooksByIDs(ids);
    return {};
  }
  // if no index, defualt to search the vector
  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.year == year) results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByYearRange(int minYear, int maxYear) {
  auto it = intIndexes.find("year");
  if (it != intIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->searchRange(minYear, maxYear, &ids))
      return getBooksByIDs(ids);
    return {};
  }

  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.year >= minYear && book.year <= maxYear) results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByRating(double rating) {
  auto it = doubleIndexes.find("rating");

  if (it != doubleIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->search(rating, &ids)) return getBooksByIDs(ids);
    return {};
  }
  // if no index, defualt to search the vector
  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.rating.has_value() && book.rating.value() == rating)
      results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByRatingRange(double ratingMin,
                                              double ratingMax) {
  auto it = doubleIndexes.find("rating");

  if (it != doubleIndexes.end()) {
    std::vector<std::size_t> ids;
    if (it->second->searchRange(ratingMin, ratingMax, &ids))
      return getBooksByIDs(ids);
    return {};
  }

  std::vector<Book> results;
  for (const Book& book : books) {
    if (book.rating.has_value() && book.rating.value() >= ratingMin &&
        book.rating.value() <= ratingMax)
      results.push_back(book);
  }
  return results;
}
bool Database::insertBook(Book book) {
  book.id = nextID++;
  auto it = std::find_if(books.begin(), books.end(),
                         [&book](const Book& b) { return book.id == b.id; });
  // book exists, do not insert it
  if (it != books.end()) {
    std::println(
        stderr,
        "Error: Book exists, if you wish to update it call updateBook method.");
    return false;
  }
  books.push_back(book);
  // wtf is this bs, life was much easier without stupid abstraction
  for (auto& [field, index] : stringIndexes) {
    if (field == "author")
      index->insert(book.author, book.id);
    else if (field == "category")
      index->insert(book.category, book.id);
    else if (field == "title")
      index->insert(book.title, book.id);
    else if (field == "book_id")
      index->insert(book.bookID, book.id);
  }
  for (auto& [field, index] : intIndexes) {
    if (field == "year") index->insert(book.year, book.id);
  }
  for (auto& [field, index] : doubleIndexes) {
    if (field == "rating" && book.rating.has_value())
      index->insert(book.rating.value(), book.id);
  }
  return true;
}
bool Database::removeBook(std::size_t id) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return id == b.id; });
  if (it == books.end()) {
    return false;
  }
  for (auto& [field, index] : stringIndexes) {
    if (field == "author")
      index->remove(it->author, id);
    else if (field == "category")
      index->remove(it->category, id);
    else if (field == "title")
      index->remove(it->title, id);
    else if (field == "book_id")
      index->remove(it->bookID, id);
  }
  for (auto& [field, index] : intIndexes) {
    if (field == "year") index->remove(it->year, id);
  }
  for (auto& [field, index] : doubleIndexes) {
    if (field == "rating" && it->rating.has_value())
      index->remove(it->rating.value(), id);
  }
  books.erase(it);
  return true;
}
bool Database::updateBook(std::size_t id, const Book& updatedBook) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return b.id == id; });

  if (it == books.end() || updatedBook.id != id) {
    return false;
  }

  for (auto& [field, index] : stringIndexes) {
    if (field == "author")
      index->remove(it->author, id);
    else if (field == "category")
      index->remove(it->category, id);
    else if (field == "title")
      index->remove(it->title, id);
    else if (field == "book_id")
      index->remove(it->bookID, id);
  }

  for (auto& [field, index] : intIndexes) {
    if (field == "year") index->remove(it->year, id);
  }

  for (auto& [field, index] : doubleIndexes) {
    if (field == "rating" && it->rating.has_value())
      index->remove(it->rating.value(), id);
  }

  *it = updatedBook;

  for (auto& [field, index] : stringIndexes) {
    if (field == "author")
      index->insert(updatedBook.author, updatedBook.id);
    else if (field == "category")
      index->insert(updatedBook.category, updatedBook.id);
    else if (field == "title")
      index->insert(updatedBook.title, updatedBook.id);
    else if (field == "book_id")
      index->insert(updatedBook.bookID, updatedBook.id);
  }
  for (auto& [field, index] : intIndexes) {
    if (field == "year") index->insert(updatedBook.year, updatedBook.id);
  }
  for (auto& [field, index] : doubleIndexes) {
    if (field == "rating" && updatedBook.rating.has_value())
      index->insert(updatedBook.rating.value(), updatedBook.id);
  }

  return true;
}
bool Database::save(const std::string& filename) const {
  nlohmann::json data = nlohmann::json::array();

  for (const Book& book : books) {
    data.push_back({{"id", book.id},
                    {"book_id", book.bookID},
                    {"title", book.title},
                    {"author", book.author},
                    {"category", book.category},
                    {"year", book.year},
                    {"pages", book.pages},
                    {"rating", book.rating},
                    {"rating_count", book.ratingCount}});
  }

  std::ofstream file(filename);
  if (!file.is_open()) return false;

  try {
    file << data.dump(4);
  } catch (const std::exception&) {
    return false;
  }

  return file.good();
}