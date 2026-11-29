#include "parser.hpp"
Parser::Parser(std::unique_ptr<Lexer> lexer): lexer_(std::move(lexer)){
  lookahead = TokenType::INVALID;
}

bool Parser::match(TokenType type){
  if(lookahead == TokenType::INVALID) lookahead = lexer_->lex().type;
  return type == lookahead;
}
void Parser::advance(){
  lookahead = lexer_->lex().type;
}

void Parser::program(){
  statement();
}
void Parser::statement(){
  if(match(TokenType::SELECT)){
    advance();
    select_statement();
  }
  else if(match(TokenType::INSERT)){
    advance();
    insert_statement();
  }
  else{
    throw std::runtime_error("statement():Invalid statement");
  }
}
void Parser::select_statement(){
  select_list();
  if(!match(TokenType::FROM)){
    throw std::runtime_error("Expected from clause");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected table name");
  }
  advance();
  if(match(TokenType::WHERE)){
    where_clause();
  }
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  advance();
}
void Parser::insert_statement(){
  if(!match(TokenType::INTO)){
    throw std::runtime_error("Expected trailing into after insert");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected table name");
  }
  advance();
  if(!match(TokenType::VALUES)){
    throw std::runtime_error("After table name expected keyword values");
  }
  advance();
  if(match(TokenType::LEFT_PAREN)){
    value_list();
    if(!match(TokenType::RIGHT_PAREN)){
      throw std::runtime_error("Mismatched paranthesis");
    }
    advance();
    if(!match(TokenType::SEMICOLON)){
      throw std::runtime_error("Missing semicolon in the end of line");
    }
    advance();
  }
  else{
    throw std::runtime_error("Missing ( paranthesis");
  }
}
void Parser::select_list(){
  if(match(TokenType::STAR)){
    advance();
  }
  else{
    column_list();
  }
}
void Parser::column_list(){
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected an identifier for columns");
  }
  advance();
  while(match(TokenType::COMMA)){
    advance();
    if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected an identifier for columns");
    }
    advance();
  }
  advance();
}
void Parser::value_list(){
  value();
  while(match(TokenType::COMMA)){
    advance();
    value();
  }
}
void Parser::where_clause(){
  advance();
  expression();
}
void Parser::expression(){
  term();
  while(match(TokenType::OR)){
    advance();
    term();
  }
}
void Parser::term(){
  factor();
  while(match(TokenType::AND)){
    advance();
    factor();
  }
}
void Parser::factor(){
  if(match(TokenType::LEFT_PAREN)){
    advance();
    expression();
    advance();
    if(!match(TokenType::RIGHT_PAREN)){
      throw std::runtime_error("Mismatched paranthesis");
    }
  }
  else{
    comparison();
  }
}
void Parser::comparison(){
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a identifier");
  }
  advance();
  comparator();
  value();
}
void Parser::value(){
  if(match(TokenType::IDENTIFIER) || match(TokenType::INTEGER)){
    advance();
    return;
  }
  else throw std::runtime_error("Invalid value");
}
void Parser::comparator(){
  if(match(TokenType::EQUAL)){
    std::cout<<"= ";
    advance();
  }
  else if(match(TokenType::NOT_EQUAL)){
    std::cout<<"!= ";
    advance();
  }
  else if(match(TokenType::LESS)){
    std::cout<<"< ";
    advance();
  }
  else if(match(TokenType::LESS_EQUAL)){
    std::cout<<"<= ";
    advance();
  }
  else if(match(TokenType::GREATER)){
    std::cout<<"> ";
    advance();
  }
  else if(match(TokenType::GREATER_EQUAL)){
    std::cout<<">= ";
    advance();
  }
  else throw std::runtime_error("Expected a comparator");
}
