#pragma once
#include <memory>
#include <vector>
#include "bplus_node.hpp"
#include "block.hpp"

class Bplus_Tree{
  private:
    static constexpr std::size_t MAX_KEYS = 3;
    std::unique_ptr<Bplus_Node> root;
    std::vector<BlockId> search(int key,Bplus_Node* node);
  public:
    Bplus_Tree();
    std::vector<BlockId> search(int key) const;
    void insert(int key, Rid rid);
    std::vector<std::pair<int,Rid>> range(int low, int high) const;
};
