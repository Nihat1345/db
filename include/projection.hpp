#pragma once
#include "abstract_operator.hpp"

class Projection: public Abstract_Operator{
  private:
    std::unique_ptr<Abstract_Operator> child_;
    std::shared_ptr<Schema> schema_;
    std::vector<std::string> fields_;
    std::vector<size_t> indices_;

  public:
    Projection(
        std::unique_ptr<Abstract_Operator> child,
        std::shared_ptr<Schema> schema,
        std::vector<std::string> fields
        );
    void init() override;
    bool next(std::shared_ptr<Row>& row) override;
    void close() override;
};
