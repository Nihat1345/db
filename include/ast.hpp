#pragma once
#include <string>
#include <variant>
#include <memory>
#include <vector>

enum class Comparator{
  EQ,
  NE,
  LT,
  GT,
  LE,
  GE
};

enum class Logical_Operator{
  AND,
  OR
};

struct Expression{
  virtual ~Expression() = default;
};

struct Statement{
  virtual ~Statement() = default;
};

struct Comparison_Expression: Expression{
  std::string column;
  Comparator op;
  std::variant<std::string,int> value;
};

struct Binary_Expression: Expression{
  Logical_Operator op;
  std::unique_ptr<Expression> left;
  std::unique_ptr<Expression> right;
};

struct Select_Statement: Statement{
  bool select_all = false;
  bool asc = true;
  std::string orderby = "";
  std::string table;
  std::vector<std::string> columns;
  std::unique_ptr<Expression> where;
};

struct Insert_Statement: Statement{
  std::vector<std::string> columns;
  std::string table;
  std::vector<std::variant<std::string,int>> values;
};

struct Delete_Statement: Statement{
   std::string table;
   std::unique_ptr<Expression> where;
};

struct Update_Statement: Statement{
  std::string table;
  std::vector<std::string> columns;
  std::vector<std::variant<std::string,int>> values;
  std::unique_ptr<Expression> where;
};

struct Index_Statement: Statement{
  std::string filter;
  std::string table;
  std::string column;
  std::variant<std::string,int> value;
};

struct Create_Statement: Statement{
  std::string table;
  std::vector<std::string> columns;
  std::vector<std::string> types;
};
