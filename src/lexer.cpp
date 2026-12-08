#include "lexer.hpp"
#include <iostream>

Lexer::Lexer(std::string source_){
  source = std::move(source_);
  index = 0;
}

Token Lexer::lex(){
  Token token;
  while(index<(int)source.size()){
    while(std::isspace(source[index])) index++;
    if(index>=(int)source.size()) break;
    switch(source[index]){
      case '=':{
                 token = {.type = TokenType::EQUAL,.lexeme = "="};
                 index++;
                 return token;
               }
      case '!':{
                 index++;
                 if(source[index] == '='){
                   token = {.type = TokenType::NOT_EQUAL,.lexeme = "!="};
                   index++;
                 }
                 else{
                   throw std::invalid_argument("Syntax error expected = in "+index);
                 }
                 return token;
               }
      case '<':{
                 if(index+1<(int)source.size() && source[index+1] == '='){
                   token = {.type = TokenType::LESS_EQUAL, .lexeme = "<="};
                   index+=2;
                 }
                 else{
                   token = {.type= TokenType::LESS, .lexeme = "<"};
                   index++;
                 }
                 return token;
               }
      case '>':{
                 if(index+1<(int)source.size() && source[index+1] == '='){
                   token ={.type = TokenType::GREATER_EQUAL, .lexeme = ">="};
                   index+=2;
                 }
                 else{
                   token = {.type= TokenType::GREATER, .lexeme = ">"};
                   index++;
                 }
                 return token ;
               }
      case '*':{
                 token = {.type = TokenType::STAR,.lexeme = "*"};
                 index++;
                 return token;
               }
      case ',':{
                 token = {.type=TokenType::COMMA,.lexeme = ","};
                 index++;
                 return token;
               }
      case '(':{
                 token = {.type=TokenType::LEFT_PAREN,.lexeme = "("};
                 index++;
                 return token;
               }

      case ')':{
                 token = {.type=TokenType::RIGHT_PAREN,.lexeme = ")"};
                 index++;
                 return token;
               }

      case ';':{
                 token = {.type=TokenType::SEMICOLON,.lexeme = ":"};
                 index++;
                 return token;
               }
      case '\'':{
                  std::string value = "";
                  index++;
                  while(source[index] != '\''){
                    value+=source[index++];
                  }
                  index++;
                  token = {.type = TokenType::STRING, .lexeme = value};
                  return token;
                }
      default:{
                if(std::isdigit(source[index])){
                  int value = 0;
                  while(std::isdigit(source[index])){
                    value*=10;
                    value += source[index]-'0';
                    index++;
                  }
                  token = {.type=TokenType::INTEGER,.lexeme = std::to_string(value)};
                  return token;
                }
                else if(std::isalnum(source[index])){
                  std::string value = "";
                  while(std::isalnum(source[index])){
                    value+=source[index];
                    index++;
                  }
                  std::transform(value.begin(),value.end(),value.begin(),
                        [](unsigned char c){return std::tolower(c);});
                  auto it = keywords.find(value);
                  if(it != keywords.end()){
                    token= {.type = it->second,.lexeme = it->first};
                    return token;
                  }
                  else {
                    token = {.type =TokenType::IDENTIFIER,.lexeme = value};
                    return token;
                  }
                }
                else{
                  token = {.type = TokenType::INVALID,.lexeme ="INVALID"};
                  return token;
                }
              }
    }
  }
  token = {.type = TokenType::INVALID,.lexeme ="INVALID"};
  return token;
}

std::string to_string(Token token){
  switch(token.type){
    case TokenType::SELECT: return "SELECT";
    case TokenType::CREATE: return "CREATE";
    case TokenType::FROM: return "FROM";
    case TokenType::TABLE: return "TABLE";
    case TokenType::VARCHAR: return "VARCHAR";
    case TokenType::WHERE: return "WHERE";
    case TokenType::INSERT: return "INSERT";
    case TokenType::INTO: return "INTO";
    case TokenType::VALUES: return "VALUES";
    case TokenType::AND: return "AND";
    case TokenType::OR: return "OR";
    case TokenType::IDENTIFIER: return "IDENTIFIER";
    case TokenType::INTEGER: return "INTEGER";
    case TokenType::STRING: return "STRING";
    case TokenType::EQUAL: return "EQUAL";
    case TokenType::NOT_EQUAL: return "NOT_EQUAL";
    case TokenType::LESS: return "LESS";
    case TokenType::GREATER: return "GREATER";
    case TokenType::LESS_EQUAL: return "LESS_EQUAL";
    case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
    case TokenType::STAR: return "STAR";
    case TokenType::COMMA: return "COMMA";
    case TokenType::LEFT_PAREN: return "LEFT_PAREN";
    case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
    case TokenType::SEMICOLON: return "SEMICOLON";
    case TokenType::END_OF_FILE: return "END_OF_FILE";
    default:{
              return "INVALID";
            }
  }
}


