#pragma once
#include "abstract_operator.hpp"
#include "schema.hpp"
#include "buffer.hpp"
#include <memory>


enum class Operator{
  EQ,
  NE,
  LT,
  GT,
  LE,
  GE
};


struct Condition{
  std::string field;
  Operator op;
  std::variant<int,std::string> value;
};

class Filter: public Abstract_Operator{
  private:
    std::unique_ptr<Abstract_Operator> child_;
    std::shared_ptr<Schema> schema_;
    Condition condition_;
    size_t column_index;
    bool evaluate(std::shared_ptr<Row> row);
  public:
    Filter(
        std::unique_ptr<Abstract_Operator> child,
        std::shared_ptr<Schema> schema,
        Condition condition
        );
    void init() override;
    bool next(std::shared_ptr<Row> row) override;
    void close() override;
};
