#pragma once 
#include <variant>
#include <memory>
#include "abstract_operator.hpp"
#include "ast.hpp"
#include "buffer_pool.hpp"
#include "projection.hpp"
#include "filter.hpp"
#include "seqscan.hpp"
#include "catalog.hpp"
#include "index.hpp"

class Planner{
  public:
    std::unique_ptr<Abstract_Operator> plan(
        Statement& statement,
        std::shared_ptr<Catalog> catalog,
        std::shared_ptr<Buffer_Pool> pool
        );
};
