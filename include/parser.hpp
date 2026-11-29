#pragma once
#include "lexer.hpp"
#include <iostream>
#include <memory>

class Parser{
  private:
    TokenType lookahead;
    std::unique_ptr<Lexer> lexer_;
    bool match(TokenType type);
    void advance();
  public:
    Parser(std::unique_ptr<Lexer> lexer);
    void program();
    void statement();
    void select_statement();
    void insert_statement();
    void select_list();
    void column_list();
    void value_list();
    void where_clause();
    void expression();
    void comparison();
    void term();
    void factor();
    void value();
    void comparator();
};
