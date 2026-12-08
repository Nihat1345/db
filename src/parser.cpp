#include "parser.hpp"
Parser::Parser(std::unique_ptr<Lexer> lexer): lexer_(std::move(lexer)){
  lookahead = TokenType::INVALID;
}

bool Parser::match(TokenType type){
  if(lookahead == TokenType::INVALID) {
    current_token = lexer_->lex();
    lookahead = current_token.type;
  }
  return type == lookahead;
}
void Parser::advance(){
  current_token = lexer_->lex();
  lookahead = current_token.type;
}


void Parser::print_ast(const Statement* stmt, const Expression* expr , int depth ){
    std::string indent(depth * 2, ' ');

    if(stmt){
        if(auto s = dynamic_cast<const Select_Statement*>(stmt)){
            std::cout << "SELECT\n";
            std::cout << indent << "  Columns: ";
            if(s->select_all) std::cout << "*";
            else for(const auto& c : s->columns) std::cout << c << " ";
            std::cout << "\n  Table: " << s->table << '\n';
            if(s->where) print_ast(nullptr, s->where.get(), depth + 1);
        }
        else if(auto p = dynamic_cast<const Insert_Statement*>(stmt)){
            std::cout << "INSERT INTO " << p->table << '\n';
            for(const auto& c : p->columns) std::cout << indent << "  Column: " << c << '\n';
            for(const auto& v : p->values){
                std::cout << indent << "  Value: ";
                std::visit([](const auto& x){ std::cout << x; }, v);
                std::cout << '\n';
            }
        }
    }
    else if(expr){
        if(auto b = dynamic_cast<const Binary_Expression*>(expr)){
            std::cout << indent << (b->op == Logical_Operator::AND ? "AND" : "OR") << '\n';
            print_ast(nullptr, b->left.get(), depth + 1);
            print_ast(nullptr, b->right.get(), depth + 1);
        }
        else if(auto c = dynamic_cast<const Comparison_Expression*>(expr)){
            const char* ops[] = {"=", "!=", "<", ">", "<=", ">="};
            std::cout << indent << c->column << " " << ops[static_cast<int>(c->op)] << " ";
            std::visit([](const auto& v){ std::cout << v; }, c->value);
            std::cout << '\n';
        }
    }
}

std::unique_ptr<Statement> Parser::program(){
  return statement();
}
std::unique_ptr<Statement> Parser::statement(){
  if(match(TokenType::SELECT)){
    advance();
    return select_statement();
  }
  else if(match(TokenType::INSERT)){
    advance();
    return insert_statement();
  }
  else if(match(TokenType::DELETE)){
    advance();
    return delete_statement();
  }
  else if(match(TokenType::UPDATE)){
    advance();
    return update_statement();
  }
  else if(match(TokenType::CREATE)){
    advance();
    return create_statement();
  }
  else{
    throw std::runtime_error("statement():Invalid statement");
  }
}
std::unique_ptr<Statement> Parser::select_statement(){
  auto node = std::make_unique<Select_Statement>();
  select_list(*node);
  if(!match(TokenType::FROM)){
    throw std::runtime_error("Expected from clause");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    std::cout<<current_token.lexeme<<std::endl;
    throw std::runtime_error("Expected table name");
  }
  node->table = current_token.lexeme;
  advance();
  if(match(TokenType::WHERE)){
    advance();
    node->where = where_clause();
  }
  if(match(TokenType::ORDER)){
    advance();
    auto [column,dir]= order_clause();
    node->orderby = column;
    node->asc = dir;
  }
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  advance();
  return node;
}
std::unique_ptr<Statement> Parser::delete_statement(){
  auto node = std::make_unique<Delete_Statement>();
  if(!match(TokenType::FROM)){
    throw std::runtime_error("Expected from keyword after delete statement");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected table name");
  }
  node->table = current_token.lexeme;
  advance();
  if(match(TokenType::WHERE)){
    advance();
    node->where = where_clause();
  }
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  advance();
  return node;
}
std::unique_ptr<Statement> Parser::insert_statement(){
  auto node = std::make_unique<Insert_Statement>();
  if(!match(TokenType::INTO)){
    throw std::runtime_error("Expected trailing into after insert");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    std::cerr<<current_token.lexeme<<std::endl;
    throw std::runtime_error("Expected table name");
  }
  node->table = current_token.lexeme;
  advance();
  if(match(TokenType::LEFT_PAREN)){
    advance();
    node->columns = column_list();
    if(!match(TokenType::RIGHT_PAREN)){
      throw std::runtime_error("Mismatched paranthesis");
    }
    advance();
  }
  if(!match(TokenType::VALUES)){
    throw std::runtime_error("After table name expected keyword values");
  }
  advance();
  if(match(TokenType::LEFT_PAREN)){
    advance();
    node->values = value_list();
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
  return node;
}

std::unique_ptr<Statement> Parser::update_statement(){
  auto node = std::make_unique<Update_Statement>();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a table name");
  }
  node->table = current_token.lexeme;
  advance();
  if(!match(TokenType::SET)){
    throw std::runtime_error("Expected SET keyword after table name");
  }
  advance();
  auto [column,value] = assignment();
  node->columns.push_back(column);
  node->values.push_back(value);
  while(match(TokenType::COMMA)){
    advance();
    auto [rcolumn,rvalue] = assignment();
    node->columns.push_back(rcolumn);
    node->values.push_back(rvalue);
  }
  if(match(TokenType::WHERE)){
    advance();
    node->where = where_clause();
  }
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  return node;
}


void Parser::select_list(Select_Statement &node){
  if(match(TokenType::STAR)){
    node.select_all = true;
    advance();
    return;
  }
  else{
    node.columns = column_list();
  }
}
std::vector<std::string> Parser::column_list(){
  std::vector<std::string> columns;
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected an identifier for columns");
  }
  while(true){
    columns.push_back(current_token.lexeme);
    advance();
    if(!match(TokenType::COMMA)) break;
    advance();
    if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected an identifier for columns");
    }
  }
  return columns;
}
std::vector<std::variant<std::string,int>> Parser::value_list(){
  std::vector<std::variant<std::string,int>> values;
  values.push_back(value());
  while(match(TokenType::COMMA)){
    advance();
    values.push_back(value());
  }
  return values;
}
std::unique_ptr<Expression> Parser::where_clause(){
  return expression();
}
std::unique_ptr<Expression> Parser::expression(){
  auto left = term();
  while(match(TokenType::OR)){
    advance();
    auto node = std::make_unique<Binary_Expression>();
    node->op = Logical_Operator::OR;
    node->left = std::move(left);
    node->right = term();
    left = std::move(node);
  }
  return left;
}
std::unique_ptr<Expression> Parser::term(){
  auto left = factor();
  while(match(TokenType::AND)){
    advance();
    auto node = std::make_unique<Binary_Expression>();
    node->left = std::move(left);
    node->op = Logical_Operator::AND;
    node->right = factor();
    left = std::move(node);
  }
  return left;
}
std::unique_ptr<Expression> Parser::factor(){
  if(match(TokenType::LEFT_PAREN)){
    advance();
    auto node = expression();
    if(!match(TokenType::RIGHT_PAREN)){
      throw std::runtime_error("Mismatched paranthesis");
    }
    advance();
    return node;
  }
  else{
    return comparison();
  }
}
std::unique_ptr<Expression> Parser::comparison(){
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a identifier");
  }
  auto node = std::make_unique<Comparison_Expression>();
  node->column = current_token.lexeme;
  advance();
  node->op = comparator();
  node->value = value();
  return node;
}
std::variant<std::string,int> Parser::value(){
  if(match(TokenType::STRING)){
    std::string val = current_token.lexeme;
    advance();
    return val;
  }
  else if(match(TokenType::INTEGER)){
    int val = std::stoi(current_token.lexeme);
    advance();
    return val;
  }
  else throw std::runtime_error("Invalid value");
}

std::unique_ptr<Statement> Parser::index_statement(){
  if(!match(TokenType::INTO)){
    throw std::runtime_error("Expecting a keyword into after index statement");
  }
  advance();
  auto node = std::make_unique<Index_Statement>();
  node->table = current_token.lexeme;
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expecting a column for indexing.");
  }
  node->column = current_token.lexeme;
  advance();
  if(!match(TokenType::EQUAL)){
    throw std::runtime_error("Expecting a equal after a attribute");
  }
  advance();
  node->value = value();
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  return node;
}

std::unique_ptr<Statement> Parser::create_statement(){
  auto node = std::make_unique<Create_Statement>();
  if(!match(TokenType::TABLE)){
    throw std::runtime_error("Ambigous create type missing table or index keyword");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a table name");
  }
  node->table = current_token.lexeme;
  advance();
  if(!match(TokenType::LEFT_PAREN)){
    throw std::runtime_error("Expected ( before identifiers");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a column name");
  }
  node->columns.push_back(current_token.lexeme);
  advance();
  if(!match(TokenType::VARCHAR) && !match(TokenType::INT)){
    throw std::runtime_error("Invalid type");
  }
  node->types.push_back(current_token.lexeme);
  advance();
  while(match(TokenType::COMMA)){
    advance();
    if(!match(TokenType::IDENTIFIER)){
      throw std::runtime_error("Expected a column name");
    }
    node->columns.push_back(current_token.lexeme);
    advance();
    if(!match(TokenType::VARCHAR) && !match(TokenType::INT)){
      throw std::runtime_error("Invalid type");
    }
    node->types.push_back(current_token.lexeme);
    advance();
  }
  if(!match(TokenType::RIGHT_PAREN)){
    throw std::runtime_error("Mismatched paranthesis");
  }
  advance();
  if(!match(TokenType::SEMICOLON)){
    throw std::runtime_error("Missing semicolon");
  }
  return node;
}



std::pair<std::string,std::variant<std::string,int>> Parser::assignment(){
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a column name");
  }
  std::string name = current_token.lexeme;
  advance();
  if(!match(TokenType::EQUAL)){
    throw std::runtime_error("Missing assingment operator");
  }
  advance();
  std::variant<std::string,int> v = value();
  return {name,v};
}
Comparator Parser::comparator(){
  if(match(TokenType::EQUAL)){
    advance();
    return Comparator::EQ;
  }
  else if(match(TokenType::NOT_EQUAL)){
    advance();
    return Comparator::NE;
  }
  else if(match(TokenType::LESS)){
    advance();
    return Comparator::LT;
  }
  else if(match(TokenType::LESS_EQUAL)){
    advance();
    return Comparator::LE;
  }
  else if(match(TokenType::GREATER)){
    advance();
    return Comparator::GT;
  }
  else if(match(TokenType::GREATER_EQUAL)){
    advance();
    return Comparator::GE;
  }
  else throw std::runtime_error("Expected a comparator");
}
std::pair<std::string,bool> Parser::order_clause(){
  if(!match(TokenType::BY)){
    throw std::runtime_error("Expected by after keyword order");
  }
  advance();
  if(!match(TokenType::IDENTIFIER)){
    throw std::runtime_error("Expected a attribute to sort");
  }
  std::string column = current_token.lexeme;
  advance();
  bool asc;
  if(match(TokenType::DESC)){
    asc = false;
    advance();
  }
  else{
    if(match(TokenType::ASC)){
      asc = true;
      advance();
    }
    asc =true;
  }
  return {column,asc};
}
