#include <cassert>
#include <string>

#include "HashTable.hpp"

int main() {
  HashTable<std::string> table;

  // Empty table
  assert(table.occupied() == 0);

  // Insert and find
  table.insert("Feynman", 1);

  auto* entry = table.find("Feynman");
  assert(entry != nullptr);
  assert(entry->bookIDs.size() == 1);
  assert(entry->bookIDs[0] == 1);

  // Duplicate key
  table.insert("Feynman", 2);

  entry = table.find("Feynman");
  assert(entry->bookIDs.size() == 2);
  assert(entry->bookIDs[1] == 2);

  // Missing key
  assert(table.find("Einstein") == nullptr);

  // Removal
  assert(table.remove("Feynman"));
  assert(table.find("Feynman") == nullptr);

  // Missing removal
  assert(!table.remove("Einstein"));
}