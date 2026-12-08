#pragma once
#include <string>
#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <vector>
#include <stdexcept>
enum class TokenType {
    SELECT,
    CREATE,
    TABLE,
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
    INT,
    VARCHAR,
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
  {"create", TokenType::CREATE},
  {"table", TokenType::TABLE},
  {"order", TokenType::ORDER},
  {"by", TokenType::BY},
  {"asc", TokenType::ASC},
  {"desc", TokenType::DESC},
  {"varchar", TokenType::VARCHAR},
  {"insert", TokenType::INSERT},
  {"into",   TokenType::INTO},
  {"int",   TokenType::INT},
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

std::string to_string(Token token);
class Lexer{
  private:
    std::string source;
    int index;
  public:
    Lexer(std::string source_);
    Token lex();
};
