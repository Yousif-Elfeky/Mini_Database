/**
 * @Yousif-Elfeky
 * Team member names: Yousif Elfeky
 * AUC ID: 900232840
 */
#include <fstream>
#include <iostream>
#include <print>
#include <string>

#include "Database.hpp"

int main(int argc, char* argv[]) {
  Database db;

  if (!db.load("Dataset/top_300_physics_books.json")) {
    std::println(stderr, "Failed to load database.");
    return 1;
  }

  db.createIndex("year", IndexType::AVL);
  db.createIndex("author", IndexType::Hash);
  db.createIndex("category", IndexType::Hash);
  db.createIndex("rating", IndexType::AVL);
  db.createIndex("id", IndexType::AVL);

  // if one filename is provided, execute commands from that file.
  if (argc == 2) {
    std::ifstream file(argv[1]);

    if (!file) {
      std::println(stderr, "Could not open file: {}", argv[1]);
      return 1;
    }
    std::string command;

    while (std::getline(file, command)) {
      // Ignore blank lines and lines beginning with --
      auto first = command.find_first_not_of(" \t\r\n");
      if (first == std::string::npos || command.compare(first, 2, "--") == 0)
        continue;
      db.executeCommand(command);
    }
    return 0;
  }

  // otherwise start the interactive terminal.
  std::println("Mini Database");
  std::println("Type 'exit' or 'quit' to close the program.");

  std::string command;
  std::string line;
  while (true) {
    std::cout << (command.empty() ? "db> " : "...> ") << std::flush;
    if (!std::getline(std::cin, line)) break;
    if (command.empty() && (line == "exit" || line == "quit")) break;
    command += line + '\n';
    // check whether the command ends with a semicolon
    const auto last = command.find_last_not_of(" \t\r\n");
    if (last != std::string::npos && command[last] == ';') {
      db.executeCommand(command);
      command.clear();
    }
  }

  std::println("Goodbye!");
  return 0;
}