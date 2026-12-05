#include "Database.hpp"

#include <stdio.h>

#include <cstdio>
#include <fstream>
#include <nlohmann/json.hpp>
#include <print>
#include <ranges>  // fancy
#include <vector>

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
    authorIndex.insert(book.author, book.id);
    categoryIndex.insert(book.category, book.id);
    yearIndex.insert(book.year, book.id);
    if (book.rating.has_value()) {
      ratingIndex.insert(book.rating.value(), book.id);
    }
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
  auto found = authorIndex.find(author);
  if (found) {
    // realy fancy ;)
    return getBooksByIDs(found->bookIDs);
  }
  return {};
}
std::vector<Book> Database::findByCategory(const std::string& category) {
  auto found = categoryIndex.find(category);
  if (found) {
    return getBooksByIDs(found->bookIDs);
  }
  return {};
}
std::vector<Book> Database::findByYear(int year) {
  std::vector<std::size_t> ids{};
  auto found = yearIndex.search(year, &ids);
  if (found) {
    return getBooksByIDs(ids);
  }
  return {};
}
std::vector<Book> Database::findByYearRange(int minYear, int maxYear) {
  std::vector<std::size_t> ids{};
  auto found = yearIndex.searchRange(minYear, maxYear, &ids);
  if (found) {
    return getBooksByIDs(ids);
  }
  return {};
}
std::vector<Book> Database::findByRating(double rating) {
  std::vector<std::size_t> ids{};
  auto found = ratingIndex.search(rating, &ids);
  if (found) {
    return getBooksByIDs(ids);
  }
  return {};
}
std::vector<Book> Database::findByRatingRange(double ratingMin,
                                              double rratingMax) {
  std::vector<std::size_t> ids{};
  auto found = ratingIndex.searchRange(ratingMin, rratingMax, &ids);
  if (found) {
    return getBooksByIDs(ids);
  }
  return {};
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
  authorIndex.insert(book.author, book.id);
  categoryIndex.insert(book.category, book.id);
  yearIndex.insert(book.year, book.id);
  if (book.rating.has_value()) ratingIndex.insert(book.rating.value(), book.id);
  return true;
}
bool Database::removeBook(std::size_t id) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return id == b.id; });
  if (it == books.end()) {
    return false;
  }
  authorIndex.remove(it->author, id);
  categoryIndex.remove(it->category, id);
  yearIndex.remove(it->year, id);
  if (it->rating.has_value()) ratingIndex.remove(it->rating.value(), id);
  books.erase(it);
  return true;
}
bool Database::updateBook(std::size_t id, const Book& updatedBook) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return b.id == id; });

  if (it == books.end() || updatedBook.id != id) {
    return false;
  }

  authorIndex.remove(it->author, id);
  categoryIndex.remove(it->category, id);
  yearIndex.remove(it->year, id);

  if (it->rating.has_value()) {
    ratingIndex.remove(it->rating.value(), id);
  }
  *it = updatedBook;

  authorIndex.insert(updatedBook.author, id);
  categoryIndex.insert(updatedBook.category, id);
  yearIndex.insert(updatedBook.year, id);
  if (updatedBook.rating.has_value()) {
    ratingIndex.insert(updatedBook.rating.value(), id);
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