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
  LeftParen,     ///< (
  RightParen,    ///< )
};
enum class AggregateType { None, Count, Average };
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
  const std::vector<QueryCondition>& getConditions() const {
    return m_conditions;
  }
  AggregateType getAggregate() const { return m_aggregate; }
  const std::string& getAggregateField() const { return m_aggregateField; }
  const std::optional<std::size_t>& getLimit() const { return m_limit; }
  bool hasOrderBy() const { return !m_orderByField.empty(); }
  const std::string& getOrderByField() const { return m_orderByField; }
  bool isDescending() const { return m_descending; }

  void parse();

 private:
  const Token& current() const;
  void advance();
  bool match(TokenType type);
  void expect(TokenType type);

  void parseSelect();
  void parseWhere();
  void parseOrderBy();
  void parseLimit();

 private:
  const std::vector<Token>& m_tokens;
  std::size_t m_position{0};
  std::vector<QueryCondition> m_conditions;
  std::optional<std::size_t> m_limit;
  std::string m_tableName;
  std::string m_orderByField;
  bool m_descending{false};
  AggregateType m_aggregate{AggregateType::None};
  std::string m_aggregateField;
};