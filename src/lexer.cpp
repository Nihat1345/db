#include "lexer.hpp"

std::vector<Token> Lexer::lex(std::string source){
  std::vector<Token> tokens;
  int index = 0;
  while(index<(int)source.size()){
    while(std::isspace(source[index])) index++;
    if(index>=(int)source.size()) break;
    switch(source[index]){
      case '=':{
                 tokens.push_back({.type = TokenType::EQUAL,.lexeme = "="});
                 index++;
                 break;
               }
      case '!':{
                 index++;
                 if(source[index] == '='){
                   tokens.push_back({.type = TokenType::NOT_EQUAL,.lexeme = "!="});
                   index++;
                 }
                 else{
                   throw std::invalid_argument("Syntax error expected = in "+index);
                 }
                 break;
               }
      case '<':{
                 if(index+1<(int)source.size() && source[index+1] == '='){
                   tokens.push_back({.type = TokenType::LESS_EQUAL, .lexeme = "<="});
                   index+=2;
                 }
                 else{
                   tokens.push_back({.type= TokenType::LESS, .lexeme = "<"});
                   index++;
                 }
                 break;
               }
      case '>':{
                 if(index+1<(int)source.size() && source[index+1] == '='){
                   tokens.push_back({.type = TokenType::GREATER_EQUAL, .lexeme = ">="});
                   index+=2;
                 }
                 else{
                   tokens.push_back({.type= TokenType::GREATER, .lexeme = ">"});
                   index++;
                 }
                 break;
               }
      case '*':{
                 tokens.push_back({.type = TokenType::STAR,.lexeme = "*"});
                 index++;
                 break;
               }
      case ',':{
                 tokens.push_back({.type=TokenType::COMMA,.lexeme = ","});
                 index++;
                 break;
               }
      case '(':{
                 tokens.push_back({.type=TokenType::LEFT_PAREN,.lexeme = "("});
                 index++;
                 break;
               }

      case ')':{
                 tokens.push_back({.type=TokenType::RIGHT_PAREN,.lexeme = ")"});
                 index++;
                 break;
               }

      case ';':{
                 tokens.push_back({.type=TokenType::SEMICOLON,.lexeme = ":"});
                 index++;
                 break;
               }
      default:{
                if(std::isdigit(source[index])){
                  int value = 0;
                  while(std::isdigit(source[index])){
                    value*=10;
                    value += source[index]-'0';
                    index++;
                  }
                  tokens.push_back({.type=TokenType::INTEGER,.lexeme = std::to_string(value)});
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
                    tokens.push_back({.type = it->second,.lexeme = it->first});
                  }
                  else tokens.push_back({.type =TokenType::IDENTIFIER,.lexeme = value});
                }
              }
    }
  }
  return tokens;
}

std::string Lexer::to_string(Token token){
  switch(token.type){
    case TokenType::SELECT: return "SELECT";
    case TokenType::FROM: return "FROM";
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


