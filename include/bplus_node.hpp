#pragma once

#include <vector>
#include <memory>
#include "record.hpp"

struct Bplus_Node{
  bool is_leaf;
  std::vector<int> keys;
  std::vector<std::vector<Rid>> values;
  std::vector<std::unique_ptr<Bplus_Node>> children;
  Bplus_Node* next_leaf = nullptr;
  explicit Bplus_Node(bool leaf):is_leaf(leaf){}
};
