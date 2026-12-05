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
std::vector<Book> Database::findByAuthor(const std::string& author) {
  auto found = authorIndex.find(author);
  if (found) {
    auto results = found->bookIDs |
                   std::views::transform([this](std::size_t id) -> const Book& {
                     return books[id - 1];
                   });  // realy fancy ;)
    std::vector<Book> r{results.begin(), results.end()};
    return r;
  }
  return {};
}
std::vector<Book> Database::findByCategory(const std::string& category) {
  auto found = categoryIndex.find(category);
  if (found) {
    auto results = found->bookIDs |
                   std::views::transform([this](std::size_t id) -> const Book& {
                     return books[id - 1];
                   });  // realy fancy ;)
    return std::vector<Book>{results.begin(), results.end()};
  }
  return {};
}
std::vector<Book> Database::findByYear(int year) {
  std::vector<std::size_t> ids{};
  auto found = yearIndex.search(year, &ids);
  if (found) {
    auto results =
        ids | std::views::transform([this](std::size_t id) -> const Book& {
          return books[id - 1];
        });  // realy fancy ;)
    return std::vector<Book>{results.begin(), results.end()};
  }
  return {};
}
std::vector<Book> Database::findByYearRange(int minYear, int maxYear) {
  std::vector<std::size_t> ids{};
  auto found = yearIndex.searchRange(minYear, maxYear, &ids);
  if (found) {
    auto results =
        ids | std::views::transform([this](std::size_t id) -> const Book& {
          return books[id - 1];
        });  // realy fancy ;)
    return std::vector<Book>{results.begin(), results.end()};
  }
  return {};
}
std::vector<Book> Database::findByRating(double rating) {
  std::vector<std::size_t> ids{};
  auto found = ratingIndex.search(rating, &ids);
  if (found) {
    auto results =
        ids | std::views::transform([this](std::size_t id) -> const Book& {
          return books[id - 1];
        });  // realy fancy ;)
    return std::vector<Book>{results.begin(), results.end()};
  }
  return {};
}
std::vector<Book> Database::findByRatingRange(double ratingMin,
                                              double rratingMax) {
  std::vector<std::size_t> ids{};
  auto found = ratingIndex.searchRange(ratingMin, rratingMax, &ids);
  if (found) {
    auto results =
        ids | std::views::transform([this](std::size_t id) -> const Book& {
          return books[id - 1];
        });  // realy fancy ;)
    return std::vector<Book>{results.begin(), results.end()};
  }
  return {};
}
bool Database::insertBook(const Book& book) {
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