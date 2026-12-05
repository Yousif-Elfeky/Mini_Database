#include <optional>
#include <print>

#include "ADTIndex.hpp"
#include "Database.hpp"

int main() {
  Database db;
  db.load("Dataset/top_300_physics_books.json");
  db.createIndex("year", IndexType::AVL);
  db.createIndex("author", IndexType::Hash);
  db.createIndex("category", IndexType::Hash);
  db.createIndex("rating", IndexType::AVL);
  std::println("Find by author reasults:");
  for (const auto& book : db.findByAuthor("Steven Weinberg")) {
    std::println("\t\t{}", book);
  }
  std::println("Find by category reasults:");
  for (const auto& book :
       db.findByCategory("Relativity, gravitation and cosmology")) {
    std::println("\t\t{}", book);
  }
  std::println("Find by year reasults:");
  for (const auto& book : db.findByYear(2000)) {
    std::println("\t\t{}", book);
  }
  std::println("Find by year range results reasults:");
  for (const auto& book : db.findByYearRange(2000, 2005)) {
    std::println("\t\t{}", book);
  }
  std::println("Find by more than rating results reasults:");
  for (const auto& book : db.findByRatingMoreThan(4.5)) {
    std::println("\t\t{}", book);
  }

  Book b{3001, "PHYS3001",   "test",       "test",      "test",
         1999, std::nullopt, std::nullopt, std::nullopt};
  db.insertBook(b);
  db.save("build/test.json");

  return 0;
}