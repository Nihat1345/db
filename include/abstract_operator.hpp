#pragma once
#include <memory>
#include "buffer.hpp"
class Abstract_Operator{
  public:
    virtual void init() = 0;
    virtual bool next(std::shared_ptr<Row>& row) = 0;
    virtual void close() = 0;
    virtual ~Abstract_Operator() = default;
};
