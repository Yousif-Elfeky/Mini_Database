#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <print>

#include "AVL.hpp"
#include "Book.hpp"
#include "HashTable.hpp"
int main() {
  std::ifstream file("Dataset/top_300_physics_books.json");
  nlohmann::json data;
  file >> data;

  HashTable<std::string> table;
  AVLTree<int> tree;
  std::vector<Book> books;

  for (int i = 0; i < 300; ++i) {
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
    books.push_back(book);
    table.insert(book.author, book.id);
    tree.insert(book.year, book.id);
  }

  auto* entry = table.find("Frank Close");

  if (entry) {
    std::cout << "Found: " << entry->key << '\n';
    for (auto id : entry->bookIDs) {
      std::cout << "Book ID: " << id << '\n';
      std::cout << "Title: " << books[id - 1].title << '\n';
      std::cout << "Author: " << books[id - 1].author << '\n';
      std::cout << "Category: " << books[id - 1].category << '\n';
      std::cout << "Year: " << books[id - 1].year << '\n';
      if (books[id - 1].pages) {
        std::cout << "Pages: " << books[id - 1].pages.value() << '\n';
      }
      if (books[id - 1].rating) {
        std::cout << "Rating: " << books[id - 1].rating.value() << '\n';
      }
      if (books[id - 1].ratingCount) {
        std::cout << "Rating Count: " << books[id - 1].ratingCount.value()
                  << '\n';
      }
    }
  }

  tree.printInorder();
  std::println("Search for 2016: {}", tree.search(2016));
  tree.remove(2016);
  tree.printInorder();
  std::println("Search for 2016: {}", tree.search(2016));
  std::println("Search for 2030: {}", tree.search(2030));
  return 0;
}