#pragma once
#include <cstddef>
#include <string>

struct Book {
  std::size_t id;
  std::string book_id;
  int curated_rank;

  std::string title;
  std::string author;
  std::string category;

  int year;
  int pages;
  double rating;

  std::string subfield;

  std::string selection_source;
  std::string selection_source_url;
  std::string catalog_lookup_url;
};