#include <optional>
#include <print>

#include "Database.hpp"

int main() {
  Database db;
  db.load("Dataset/top_300_physics_books.json");
  db.createIndex("year", IndexType::AVL);
  db.createIndex("author", IndexType::Hash);
  db.createIndex("category", IndexType::Hash);
  db.createIndex("rating", IndexType::AVL);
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

  db.executeCommand("SELECT * FROM books WHERE author = \"Steven Weinberg\";");
  db.executeCommand("SELECT * FROM books WHERE year = 2000;");
  db.executeCommand("SELECT * FROM books WHERE rating = 4.5;");

  return 0;
}