#pragma once
#include "lexer.hpp"
#include "ast.hpp"
#include <variant>
#include <iostream>
#include <memory>

class Parser{
  private:
    TokenType lookahead;
    Token current_token;
    std::unique_ptr<Lexer> lexer_;
    bool match(TokenType type);
    std::pair<std::string,std::variant<std::string,int>> assignment();
    void advance();
  public:
    Parser(std::unique_ptr<Lexer> lexer);
    std::unique_ptr<Statement> program();
    std::unique_ptr<Statement> statement();
    std::unique_ptr<Statement> select_statement();
    std::unique_ptr<Statement> insert_statement();
    std::unique_ptr<Statement> delete_statement();
    std::unique_ptr<Statement> update_statement();
    std::unique_ptr<Statement> index_statement();
    std::unique_ptr<Statement> create_statement();
    void select_list(Select_Statement& node);
    std::vector<std::string> column_list();
    std::vector<std::variant<std::string,int>> value_list();
    std::unique_ptr<Expression> where_clause();
    std::pair<std::string,bool> order_clause();
    std::unique_ptr<Expression> expression();
    std::unique_ptr<Expression> comparison();
    std::unique_ptr<Expression> term();
    std::unique_ptr<Expression> factor();
    std::variant<std::string,int> value();
    Comparator comparator();
    void print_ast(const Statement* stmt,
        const Expression* expr = nullptr, 
        int depth = 0);
};
