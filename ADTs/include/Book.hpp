#pragma once
#include <cstddef>
#include <format>
#include <optional>
#include <print>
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

template <>
struct std::formatter<Book> {
  constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
  auto format(const Book& b, std::format_context& ctx) const {
    return std::format_to(ctx.out(),
                          "BOOK: ID = {}, title = \"{}\", author = \"{}\" ",
                          b.id, b.title, b.author);
  }
};