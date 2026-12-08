#include "QueryProcessor.hpp"

#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>
std::vector<Token> QueryTokenizer::tokenize(const std::string& input) {
  std::vector<Token> tokens;
  std::size_t i = 0;

  while (i < input.size()) {
    char c = input[i];

    if (std::isspace(static_cast<unsigned char>(c))) {
      ++i;
      continue;
    }
    // if token is a word, which is determened as a sequence of characters that
    // starts with a letter and is followed by zero or more
    // letters, or numbers.
    if (std::isalpha(static_cast<unsigned char>(c))) {
      std::size_t start = i++;
      // keep consuming while the character is a letter or a number
      while (i < input.size() &&
             std::isalnum(static_cast<unsigned char>(input[i])))
        ++i;
      // consume the whole word
      tokens.push_back({TokenType::Word, input.substr(start, i - start)});
      continue;
    }

    // if token is a string, which is determened as a sequence of characters
    // that starts with a double quote and is followed by zero or more
    // characters that are not a double quote, and ends with a double quote.
    if (c == '"') {
      std::size_t start = ++i;
      while (i < input.size() && input[i] != '"') ++i;
      // if there is no closing quote, throw an error, give a hint at the place
      // of that error.
      if (i == input.size()) {
        std::string hint = input.substr(start - 1, i - start + 1);
        std::string error_msg = "Unterminated string: " + hint + " \" missing";
        throw std::runtime_error(error_msg);
      }
      tokens.push_back({TokenType::String, input.substr(start, i - start)});
      ++i;
      continue;
    }
    // if token is a number, which is determened as a sequence of characters
    // that starts with a digit or a negative sign followed by a digit,
    // and is followed by zero or more digits or a dot followed by zero or more
    // digits.
    if (std::isdigit(static_cast<unsigned char>(c)) ||
        (c == '-' && i + 1 < input.size() &&
         std::isdigit(static_cast<unsigned char>(input[i + 1])))) {
      std::size_t start = i++;
      while (i < input.size() &&
             std::isdigit(static_cast<unsigned char>(input[i])))
        ++i;  // consume digits
      if (i < input.size() && input[i] == '.') {
        ++i;  // consume decimal point
        if (i == input.size() ||
            !std::isdigit(static_cast<unsigned char>(input[i])))
          throw std::runtime_error("Invalid number");
        while (i < input.size() &&
               std::isdigit(static_cast<unsigned char>(input[i])))
          ++i;  // consume digits
      }
      tokens.push_back({TokenType::Number, input.substr(start, i - start)});
      continue;
    }
    // logical operators which are <=, >=, !=, peak at the 2 characters
    if (i + 1 < input.size() && input[i + 1] == '=') {
      if (c == '<')
        tokens.push_back({TokenType::LessEqual, "<="});
      else if (c == '>')
        tokens.push_back({TokenType::GreaterEqual, ">="});
      else if (c == '!')
        tokens.push_back({TokenType::NotEqual, "!="});
      else
        throw std::runtime_error("Invalid operator");
      i += 2;
      continue;
    }
    // single character tokens which are *, =, <, >, ;, ,
    switch (c) {
      case '*':
        tokens.push_back({TokenType::Star, "*"});
        break;
      case '=':
        tokens.push_back({TokenType::Equal, "="});
        break;
      case '<':
        tokens.push_back({TokenType::Less, "<"});
        break;
      case '>':
        tokens.push_back({TokenType::Greater, ">"});
        break;
      case ';':
        tokens.push_back({TokenType::Semicolon, ";"});
        break;
      case ',':
        tokens.push_back({TokenType::Comma, ","});
        break;
      case '(':
        tokens.push_back({TokenType::LeftParen, "("});
        break;
      case ')':
        tokens.push_back({TokenType::RightParen, ")"});
        break;
      default:
        throw std::runtime_error("Unexpected character");
    }
    ++i;
  }
  return tokens;
}

void QueryParser::parse() { parseSelect(); }
const Token& QueryParser::current() const {
  if (m_position >= m_tokens.size())
    throw std::runtime_error("Unexpected end of query");

  return m_tokens[m_position];
}
void QueryParser::advance() {
  if (m_position < m_tokens.size()) ++m_position;
}
bool QueryParser::match(TokenType type) {
  if (m_position < m_tokens.size() && current().type == type) {
    // this is probably incorrect, match should just match the current token
    advance();
    return true;
  }
  return false;
}
void QueryParser::expect(TokenType type) {
  if (!match(type)) throw std::runtime_error("Unexpected token");
}
void QueryParser::parseSelect() {
  expect(TokenType::Word);
  if (m_tokens[m_position - 1].value != "SELECT")
    throw std::runtime_error("Expected SELECT");

  if (match(TokenType::Star)) {
    m_aggregate = AggregateType::None;
  } else if (current().type == TokenType::Word) {
    // handel agrigate functions
    std::string function = current().value;
    advance();
    expect(TokenType::LeftParen);
    if (function == "COUNT") {
      m_aggregate = AggregateType::Count;
      expect(TokenType::Star);
    } else if (function == "AVERAGE") {
      m_aggregate = AggregateType::Average;
      if (current().type != TokenType::Word)
        throw std::runtime_error("Expected field name");

      m_aggregateField = current().value;
      advance();
    } else {
      throw std::runtime_error("Unknown aggregate function");
    }
    expect(TokenType::RightParen);
  } else {
    throw std::runtime_error("Expected * or aggregate function");
  }
  expect(TokenType::Word);
  if (m_tokens[m_position - 1].value != "FROM")
    throw std::runtime_error("Expected FROM");

  // set the table name
  expect(TokenType::Word);
  m_tableName = m_tokens[m_position - 1].value;

  if (m_position < m_tokens.size() && current().type == TokenType::Word) {
    if (current().value == "WHERE") {
      parseWhere();
    }
  }
  if (m_position < m_tokens.size() && current().type == TokenType::Word &&
      current().value == "ORDER") {
    parseOrderBy();
  }
  if (m_position < m_tokens.size() && current().type == TokenType::Word &&
      current().value == "LIMIT") {
    parseLimit();
  }
  expect(TokenType::Semicolon);

  if (m_position != m_tokens.size())
    throw std::runtime_error("Unexpected tokens after query");
}
void QueryParser::parseWhere() {
  if (current().value != "WHERE") throw std::runtime_error("Expected WHERE");
  advance();  // advance the position
  while (true) {
    if (current().type != TokenType::Word)
      throw std::runtime_error("Expected field name");

    std::string field = current().value;
    advance();
    // get comparison operator
    TokenType operation = current().type;

    // check if the operator is valid
    if (operation != TokenType::Equal && operation != TokenType::NotEqual &&
        operation != TokenType::Less && operation != TokenType::Greater &&
        operation != TokenType::LessEqual &&
        operation != TokenType::GreaterEqual)
      throw std::runtime_error("Expected comparison operator");

    // advance the position
    advance();

    // get comparison value
    if (current().type != TokenType::String &&
        current().type != TokenType::Number)
      throw std::runtime_error("Expected comparison value");

    TokenType valueType = current().type;
    std::string value = current().value;
    advance();

    m_conditions.push_back(QueryCondition{field, operation, value, valueType});

    // check if there is another condition after this
    if (m_position < m_tokens.size() && current().type == TokenType::Word &&
        current().value == "AND") {
      advance();
      continue;
    }
    break;
  }
}
void QueryParser::parseOrderBy() {
  // consume the ORDER word
  expect(TokenType::Word);

  if (current().value != "BY") throw std::runtime_error("Expected BY");
  // consume the BY word
  expect(TokenType::Word);
  // get field name
  if (current().type != TokenType::Word)
    throw std::runtime_error("Expected field name");

  m_orderByField = current().value;

  // advance the position
  advance();

  // check if the next token is DESC
  if (current().type != TokenType::Word)
    throw std::runtime_error("Expected DESC or ASC");

  if (current().value == "DESC") {
    m_descending = true;
  } else if (current().value == "ASC") {
    m_descending = false;
  } else {
    throw std::runtime_error("Expected DESC or ASC");
  }

  advance();
}
void QueryParser::parseLimit() {
  advance();  // consume LIMIT

  if (current().type != TokenType::Number ||
      current().value.find('.') != std::string::npos ||
      current().value.front() == '-') {
    throw std::runtime_error("Expected a non-negative integer for LIMIT");
  }

  try {
    m_limit = std::stoull(current().value);
  } catch (const std::exception&) {
    throw std::runtime_error("Invalid LIMIT value");
  }

  advance();
}
