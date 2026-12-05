#pragma once
#include <cstddef>
#include <format>
#include <nlohmann/json.hpp>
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
// Define how to serialize and deserialize Book objects toJSON using
inline void to_json(nlohmann::json& j, const Book& b) {
  j = {{"id", b.id},
       {"book_id", b.bookID},
       {"title", b.title},
       {"author", b.author},
       {"category", b.category},
       {"year", b.year},
       {"pages", b.pages ? nlohmann::json(*b.pages) : nlohmann::json(nullptr)},
       {"rating",
        b.rating ? nlohmann::json(*b.rating) : nlohmann::json(nullptr)},
       {"rating_count", b.ratingCount ? nlohmann::json(*b.ratingCount)
                                      : nlohmann::json(nullptr)}};
}