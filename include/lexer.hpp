#pragma once
#include <string>
#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <vector>
#include <stdexcept>
enum class TokenType {
    SELECT,
    FROM,
    WHERE,
    INSERT,
    INTO,
    VALUES,
    DELETE,
    UPDATE,
    ORDER,
    BY,
    ASC,
    DESC,
    SET,
    AND,
    OR,
    IDENTIFIER,
    INTEGER,
    STRING,
    EQUAL,
    NOT_EQUAL,
    LESS,
    GREATER,
    LESS_EQUAL,
    GREATER_EQUAL,
    STAR,
    COMMA,
    LEFT_PAREN,
    RIGHT_PAREN,
    SEMICOLON,
    END_OF_FILE,
    INVALID
};

static const std::unordered_map<std::string,TokenType> keywords = {
  {"select", TokenType::SELECT},
  {"order", TokenType::ORDER},
  {"by", TokenType::BY},
  {"asc", TokenType::ASC},
  {"desc", TokenType::DESC},
  {"insert", TokenType::INSERT},
  {"into",   TokenType::INTO},
  {"values", TokenType::VALUES},
  {"delete", TokenType::DELETE},
  {"update", TokenType::UPDATE},
  {"set", TokenType::SET},
  {"from", TokenType::FROM},
  {"where", TokenType::WHERE},
  {"and", TokenType::AND},
  {"or", TokenType::OR}
};

struct Token{
  TokenType type;
  std::string lexeme;
};

class Lexer{
  private:
    std::string source;
    int index;
  public:
    Lexer(std::string source_);
    Token lex();
    std::string to_string(Token token);
};
