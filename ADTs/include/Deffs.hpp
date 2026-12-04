#pragma once
#include <cstddef>
#include <string>

struct Book {
  std::size_t id;
  std::string bookID;
  std::string title;
  std::string author;
  std::string category;
  int year;
  int pages;
  double rating;
  int ratingCount;
};