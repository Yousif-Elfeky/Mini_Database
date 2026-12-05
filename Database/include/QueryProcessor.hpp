#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

enum class TokenType {
  Word,          ///< SELECT, FROM, books, author, AND
  String,        ///< "Richard Feynman"
  Number,        ///< 2020, 8.5
  Star,          ///< *
  Equal,         ///< =
  NotEqual,      ///< !=
  Less,          ///< <
  Greater,       ///< >
  LessEqual,     ///< <=
  GreaterEqual,  ///< >=
  Semicolon,     ///< ;
  Comma,         ///< ,
};
struct QueryCondition {
  std::string field;
  TokenType operation;
  std::string value;
  TokenType valueType;
};

struct Token {
  TokenType type;
  std::string value;
};

class QueryTokenizer {
 public:
  static std::vector<Token> tokenize(const std::string& input);
};
class QueryParser {
 public:
  QueryParser(const std::vector<Token>& tokens) : m_tokens(tokens) {}
  const std::string& getTableName() const { return m_tableName; }
  const std::optional<QueryCondition>& getCondition() const {
    return m_condition;
  }
  void parse();

 private:
  const std::vector<Token>& m_tokens;
  std::size_t m_position{0};
  std::optional<QueryCondition> m_condition;
  std::string m_tableName;

  const Token& current() const;
  void advance();
  bool match(TokenType type);
  void expect(TokenType type);

  void parseSelect();
  void parseWhere();
};