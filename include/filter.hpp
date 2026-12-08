#pragma once
#include "abstract_operator.hpp"
#include "schema.hpp"
#include "buffer.hpp"
#include "ast.hpp"
#include <memory>

class Filter: public Abstract_Operator{
  private:
    std::unique_ptr<Abstract_Operator> child_;
    std::shared_ptr<Schema> schema_;
    std::unique_ptr<Expression> condition_;
    bool evaluate(const Expression* expr,Row& row);
    int column_index;
  public:
    Filter(
        std::unique_ptr<Abstract_Operator> child,
        std::shared_ptr<Schema> schema,
        std::unique_ptr<Expression> condition
        );
    void init() override;
    bool next(std::shared_ptr<Row>& row) override;
    void close() override;
};
