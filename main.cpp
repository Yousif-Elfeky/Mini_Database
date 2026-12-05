#include <optional>
#include <print>

#include "Database.hpp"
#include "QueryProcessor.hpp"

int main() {
  Database db;
  db.load("Dataset/top_300_physics_books.json");
  db.createIndex("year", IndexType::AVL);
  db.createIndex("author", IndexType::Hash);
  db.createIndex("category", IndexType::Hash);
  db.createIndex("rating", IndexType::AVL);
  db.createIndex("id", IndexType::AVL);
  std::println("Find by author reasults:");
  for (const auto& book : db.search<std::string>("author", "Steven Weinberg")) {
    std::println("\t\t{}", book);
  }
  std::println("Find by category reasults:");
  for (const auto& book : db.search<std::string>(
           "category", "Relativity, gravitation and cosmology")) {
    std::println("\t\t{}", book);
  }
  std::println("Find by year reasults:");
  for (const auto& book : db.search<int>("year", 2000)) {
    std::println("\t\t{}", book);
  }
  std::println("Find by year range results reasults:");
  for (const auto& book : db.search<int>("year", 2000, 2005)) {
    std::println("\t\t{}", book);
  }
  Book b{3001, "PHYS3001",   "test",       "test",      "test",
         1999, std::nullopt, std::nullopt, std::nullopt};
  db.insertBook(b);
  db.updateBook(1, b);
  db.save("build/test.json");

  auto tokens = QueryTokenizer::tokenize(
      "SELECT * FROM books WHERE year = 1990 ORDER BY rating ASC;");
  QueryParser parser(tokens);
  parser.parse();
  std::println("Table: {}", parser.getTableName());

  db.executeQuery(parser);

  return 0;
}