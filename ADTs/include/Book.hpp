#pragma once
#include <cstddef>
#include <optional>
#include <string>

struct Book {
  std::size_t id;
  std::string bookID;
  std::string title;
  std::string author;
  std::string category;
  int year;
  std::optional<int> pages;
  std::optional<double> rating;
  std::optional<int> ratingCount;
};