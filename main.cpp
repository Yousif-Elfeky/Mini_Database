#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

#include "Book.hpp"
#include "HashTable.hpp"

int main() {
  std::ifstream file("temp.json");
  nlohmann::json data;
  file >> data;

  Book book{data[0]["id"].get<std::size_t>(),
            data[0]["book_id"].get<std::string>(),
            data[0]["title"].get<std::string>(),
            data[0]["author"].get<std::string>(),
            data[0]["category"].get<std::string>(),
            data[0]["year"].get<int>(),
            data[0]["pages"].get<int>(),
            data[0]["rating"].get<double>(),
            data[0]["rating_count"].get<int>()};

  std::cout << book.title << '\n' << book.author << '\n';

  HashTable<std::string> table;
  table.insert(book.author, book.id);

  auto* entry = table.find(book.author);

  if (entry) {
    std::cout << "Found: " << entry->key << '\n';
    for (auto id : entry->bookIDs) std::cout << "Book ID: " << id << '\n';
  }

  return 0;
}