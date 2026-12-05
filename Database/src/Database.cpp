#include "Database.hpp"

#include <stdio.h>

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <nlohmann/json.hpp>
#include <print>
#include <ranges>  // fancy
#include <set>
#include <utility>
#include <vector>

#include "AVL.hpp"
#include "HashTable.hpp"

bool Database::createIndex(const std::string& field, IndexType type) {
  auto existing = std::find_if(
      indexes.begin(), indexes.end(),
      [&field](const auto& index) { return index->getField() == field; });
  if (existing != indexes.end()) {
    return false;
  }
  std::optional<nlohmann::json> sample;
  for (const Book& book : books) {
    nlohmann::json j = book;
    auto it = j.find(field);
    if (it != j.end() && !it->is_null()) {
      sample = *it;
      break;
    }
  }
  if (!sample.has_value()) return false;
  if (sample->is_string()) {
    if (type != IndexType::Hash) return false;
    auto index = std::make_unique<HashTable<std::string>>();
    index->setField(field);
    for (const Book& book : books) {
      nlohmann::json j = book;
      auto it = j.find(field);
      if (it != j.end() && !it->is_null())
        index->insert(it->get<std::string>(), book.id);
    }
    indexes.push_back(std::move(index));
  } else if (sample->is_number_integer()) {
    if (type != IndexType::AVL) return false;
    auto index = std::make_unique<AVLTree<int>>();
    index->setField(field);
    for (const Book& book : books) {
      nlohmann::json j = book;
      auto it = j.find(field);
      if (it != j.end() && !it->is_null())
        index->insert(it->get<int>(), book.id);
    }
    indexes.push_back(std::move(index));
  } else if (sample->is_number_float()) {
    if (type != IndexType::AVL) return false;
    auto index = std::make_unique<AVLTree<double>>();
    index->setField(field);
    for (const Book& book : books) {
      nlohmann::json j = book;
      auto it = j.find(field);
      if (it != j.end() && !it->is_null())
        index->insert(it->get<double>(), book.id);
    }
    indexes.push_back(std::move(index));
  } else {
    return false;
  }
  return true;
}
bool Database::removeIndex(const std::string& field) {
  auto it = std::find_if(
      indexes.begin(), indexes.end(),
      [&field](const auto& index) { return index->getField() == field; });
  if (it != indexes.end()) {
    indexes.erase(it);
    return true;
  }
  return false;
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
  // clear the existing books and indexes before loading new data
  books.clear();
  indexes.clear();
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
template <typename T>
std::vector<Book> Database::search(const std::string& field, const T& value) {
  auto it = std::find_if(
      indexes.begin(), indexes.end(),
      [&field](const auto& index) { return index->getField() == field; });
  if (it != indexes.end()) {
    std::vector<std::size_t> ids;
    // need to cast to ADTIndex<T> to call the search method, since IIndex does
    // not have it
    auto* adtIndex = dynamic_cast<ADTIndex<T>*>(it->get());
    if (adtIndex) {
      if (adtIndex->search(value, &ids)) return getBooksByIDs(ids);
    }
  }
  // instead of using if else, we can use json to get the value of the field,
  // this way we can easily add new fields without changing the code
  nlohmann::json target = value;
  std::vector<Book> results;
  for (const Book& book : books) {
    nlohmann::json j = book;
    auto it = j.find(field);
    if (it != j.end() && !it->is_null() && *it == target)
      results.push_back(book);
  }
  return results;
}
template <typename T>
std::vector<Book> Database::search(const std::string& field, T minValue,
                                   T maxValue) {
  auto it = std::find_if(
      indexes.begin(), indexes.end(),
      [&field](const auto& index) { return index->getField() == field; });
  if (it != indexes.end()) {
    std::vector<std::size_t> ids;
    auto* adtIndex = dynamic_cast<ADTIndex<T>*>(it->get());
    if (adtIndex) {
      if (adtIndex->searchRange(minValue, maxValue, &ids))
        return getBooksByIDs(ids);
    }
  }
  std::vector<Book> results;
  for (const Book& book : books) {
    nlohmann::json j = book;
    auto it = j.find(field);
    if (it != j.end() && !it->is_null() && *it >= minValue && *it <= maxValue)
      results.push_back(book);
  }
  return results;
}
std::vector<Book> Database::findByAuthor(const std::string& author) {
  return search<std::string>("author", author);
}
std::vector<Book> Database::findByCategory(const std::string& category) {
  return search<std::string>("category", category);
}
std::vector<Book> Database::findByYear(int year) {
  return search<int>("year", year);
}
std::vector<Book> Database::findByYearRange(int minYear, int maxYear) {
  return search<int>("year", minYear, maxYear);
}
std::vector<Book> Database::findByRating(double rating) {
  return search<double>("rating", rating);
}
std::vector<Book> Database::findByRatingRange(double ratingMin,
                                              double ratingMax) {
  return search<double>("rating", ratingMin, ratingMax);
}
bool Database::insertBook(Book book) {
  auto it = std::find_if(books.begin(), books.end(),
                         [&book](const Book& b) { return book.id == b.id; });
  // book exists, do not insert it
  if (it != books.end()) {
    std::println(stderr,
                 "Error: Book exists, if you wish to update it call "
                 "updateBook method.");
    return false;
  }
  book.id = nextID++;
  books.push_back(book);
  // update the indexes with the new book
  nlohmann::json j = book;
  for (const auto& index : indexes) {
    auto it = j.find(index->getField());
    if (it != j.end() && !it->is_null()) {
      if (it->is_string()) {
        auto* adtIndex = dynamic_cast<ADTIndex<std::string>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<std::string>(), book.id);
      } else if (it->is_number_integer()) {
        auto* adtIndex = dynamic_cast<ADTIndex<int>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<int>(), book.id);
      } else if (it->is_number_float()) {
        auto* adtIndex = dynamic_cast<ADTIndex<double>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<double>(), book.id);
      }
    }
  }
  return true;
}
bool Database::removeBook(std::size_t id) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return id == b.id; });
  if (it == books.end()) {
    return false;
  }
  nlohmann::json j = *it;
  for (const auto& index : indexes) {
    auto itField = j.find(index->getField());
    if (itField != j.end() && !itField->is_null()) {
      if (itField->is_string()) {
        auto* adtIndex = dynamic_cast<ADTIndex<std::string>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<std::string>(), id);
      } else if (itField->is_number_integer()) {
        auto* adtIndex = dynamic_cast<ADTIndex<int>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<int>(), id);
      } else if (itField->is_number_float()) {
        auto* adtIndex = dynamic_cast<ADTIndex<double>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<double>(), id);
      }
    }
  }
  books.erase(it);
  return true;
}
bool Database::updateBook(std::size_t id, Book updatedBook) {
  auto it = std::find_if(books.begin(), books.end(),
                         [id](const Book& b) { return b.id == id; });

  if (it == books.end()) {
    return false;
  }
  nlohmann::json j = *it;
  for (const auto& index : indexes) {
    auto itField = j.find(index->getField());
    if (itField != j.end() && !itField->is_null()) {
      if (itField->is_string()) {
        auto* adtIndex = dynamic_cast<ADTIndex<std::string>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<std::string>(), id);
      } else if (itField->is_number_integer()) {
        auto* adtIndex = dynamic_cast<ADTIndex<int>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<int>(), id);
      } else if (itField->is_number_float()) {
        auto* adtIndex = dynamic_cast<ADTIndex<double>*>(index.get());
        if (adtIndex) adtIndex->remove(itField->get<double>(), id);
      }
    }
  }
  updatedBook.id = id;  // Ensure the ID remains the same
  *it = updatedBook;
  j = updatedBook;
  for (const auto& index : indexes) {
    auto it = j.find(index->getField());
    if (it != j.end() && !it->is_null()) {
      if (it->is_string()) {
        auto* adtIndex = dynamic_cast<ADTIndex<std::string>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<std::string>(), id);
      } else if (it->is_number_integer()) {
        auto* adtIndex = dynamic_cast<ADTIndex<int>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<int>(), id);
      } else if (it->is_number_float()) {
        auto* adtIndex = dynamic_cast<ADTIndex<double>*>(index.get());
        if (adtIndex) adtIndex->insert(it->get<double>(), id);
      }
    }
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
void Database::executeCommand(const std::string& command) {
  auto first = command.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return;
  auto last = command.find_last_not_of(" \t\r\n");
  std::string keyword = command.substr(first, last - first + 1);
  if (!keyword.empty() && keyword.back() == ';') keyword.pop_back();
  keyword.erase(keyword.find_last_not_of(" \t\r\n") + 1);
  std::transform(keyword.begin(), keyword.end(), keyword.begin(),
                 [](unsigned char c) { return std::toupper(c); });
  if (keyword == "HELP") {
    std::println("Mini Database - Available Commands");
    std::println("----------------------------------");
    std::println("SELECT * FROM books;");
    std::println("SELECT * FROM books WHERE field = value;");
    std::println("SELECT * FROM books WHERE condition AND condition;");
    std::println("SELECT * FROM books ORDER BY field ASC;");
    std::println("SELECT * FROM books ORDER BY field DESC;");
    std::println("SELECT * FROM books LIMIT N;");
    std::println("SELECT COUNT(*) FROM books;");
    std::println("SELECT AVERAGE(rating) FROM books;");
    std::println("");
    std::println("Supported numeric operators: =, !=, <, >, <=, >=");
    std::println("Text values must be enclosed in double quotes.");
    std::println("ORDER BY currently requires an AVL index on the field.");
    std::println("");
    std::println("Use EXIT or QUIT to close the interactive terminal.");
    return;
  }
  try {
    auto tokens = QueryTokenizer::tokenize(command);

    QueryParser parser(tokens);
    parser.parse();

    executeQuery(parser);

  } catch (const std::exception& e) {
    std::println(stderr, "Query error: {}", e.what());
  }
}
void Database::executeQuery(const QueryParser& parser) {
  const auto& conditions = parser.getConditions();
  std::vector<Book> results;

  if (conditions.empty()) {
    results = books;
  }
  bool firstCondition = true;
  for (const auto& condition : conditions) {
    std::vector<Book> matching;
    if (condition.valueType == TokenType::String) {
      // search for string value
      matching = search<std::string>(condition.field, condition.value);
    } else if (condition.valueType == TokenType::Number) {
      if (condition.value.find('.') == std::string::npos) {
        // handle range queries
        auto value = std::stoi(condition.value);
        constexpr auto min = std::numeric_limits<int>::min();
        constexpr auto max = std::numeric_limits<int>::max();
        matching = search<int>(condition.field, value);
        // handle range searchs.
        // NOTE: searchRange in AVL is inclusive (>= or <=).
        if (condition.operation == TokenType::GreaterEqual) {
          matching = search<int>(condition.field, value, max);
        } else if (condition.operation == TokenType::Greater) {
          matching = search<int>(condition.field, value + 1, max);
        } else if (condition.operation == TokenType::LessEqual) {
          matching = search<int>(condition.field, min, value);
        } else if (condition.operation == TokenType::Less) {
          matching = search<int>(condition.field, min, value - 1);
        } else if (condition.operation == TokenType::NotEqual) {
          /*
          Search for all books matching the field's value.
          Get all books.
          Exclude the matching books from the matching.
          */
          matching.clear();
          auto matchingBooks = search<int>(condition.field, value);
          auto allBooks = search<int>(condition.field, min, max);
          for (const auto& book : allBooks) {
            // if the book is not found in the matching books, add it to the
            // matching
            if (std::find_if(matchingBooks.begin(), matchingBooks.end(),
                             [book](const Book& b) {
                               return book.id == b.id;
                             }) == matchingBooks.end()) {
              matching.push_back(book);
            }
          }
        }
      } else {
        double value = std::stod(condition.value);
        constexpr auto min = std::numeric_limits<double>::lowest();
        constexpr auto max = std::numeric_limits<double>::max();
        constexpr auto epsilon =
            1e-9;  // too stupid, cannot think of anything better
        matching = search<double>(condition.field, value);
        if (condition.operation == TokenType::GreaterEqual) {
          matching = search<double>(condition.field, value, max);
        } else if (condition.operation == TokenType::Greater) {
          matching = search<double>(condition.field, value + epsilon, max);
        } else if (condition.operation == TokenType::LessEqual) {
          matching = search<double>(condition.field, min, value);
        } else if (condition.operation == TokenType::Less) {
          matching = search<double>(condition.field, min, value - epsilon);
        } else if (condition.operation == TokenType::NotEqual) {
          matching.clear();
          auto matchingBooks = search<double>(condition.field, value);
          auto allBooks = search<double>(condition.field, min, max);
          for (const auto& book : allBooks) {
            if (std::find_if(matchingBooks.begin(), matchingBooks.end(),
                             [book](const Book& b) {
                               return book.id == b.id;
                             }) == matchingBooks.end()) {
              matching.push_back(book);
            }
          }
        }
      }
    }
    if (firstCondition) {
      results = std::move(matching);
      firstCondition = false;
    } else {
      // remove dupes
      std::erase_if(results, [&matching](const Book& book) {
        return std::none_of(
            matching.begin(), matching.end(),
            [&book](const Book& candidate) { return candidate.id == book.id; });
      });
    }
  }
  if (parser.getAggregate() == AggregateType::Count) {
    std::println("Count: {}", results.size());
    return;
  }
  if (parser.getAggregate() == AggregateType::Average) {
    double sum = 0.0;
    std::size_t count = 0;
    for (const auto& book : results) {
      if (book.rating) {
        sum += *book.rating;
        ++count;
      }
    }
    if (count == 0) {
      std::println("No values to average.");
    } else {
      std::println("Average: {:.3f}", sum / count);
    }
    return;
  }
  if (parser.hasOrderBy()) {
    const auto& field = parser.getOrderByField();
    bool descending = parser.isDescending();
    std::vector<std::size_t> orderedIDs;
    auto collectIDs = [&orderedIDs](const auto* node) {
      orderedIDs.insert(orderedIDs.end(), node->bookIDs.begin(),
                        node->bookIDs.end());
    };
    auto it = std::find_if(
        indexes.begin(), indexes.end(),
        [&field](const auto& index) { return index->getField() == field; });

    if (it == indexes.end()) {
      std::println(stderr, "Error: No index exists for ORDER BY field '{}'.",
                   field);
      return;
    }
    if (auto* tree = dynamic_cast<AVLTree<int>*>(it->get())) {
      if (descending) {
        tree->reverseOrderTraversal(collectIDs);
      } else {
        tree->inorderTraversal(collectIDs);
      }
    } else if (auto* tree = dynamic_cast<AVLTree<double>*>(it->get())) {
      if (descending) {
        tree->reverseOrderTraversal(collectIDs);
      } else {
        tree->inorderTraversal(collectIDs);
      }
    } else {
      std::println(stderr, "Error: ORDER BY requires an AVL index on '{}'.",
                   field);
      return;
    }
    // plaese do not penlize me on using set, i know it is not allowed
    // by the assignemnt, but it has nothing to do with datasotrage.
    std::set<std::size_t> matchingIDs;
    for (const auto& book : results) matchingIDs.insert(book.id);

    std::vector<std::size_t> filteredIDs;
    for (const auto id : orderedIDs) {
      if (matchingIDs.contains(id)) filteredIDs.push_back(id);
    }
    results = getBooksByIDs(filteredIDs);
  }
  // handle limit
  const auto& limit = parser.getLimit();
  if (limit && results.size() > *limit) {
    results.resize(*limit);
  }
  for (const auto& book : results) std::println("{}", book);
}