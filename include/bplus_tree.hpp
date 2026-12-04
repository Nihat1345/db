#pragma once
#include <memory>
#include <vector>
#include "bplus_node.hpp"
#include "block.hpp"

class Bplus_Tree{
  private:
    static constexpr std::size_t MAX_KEYS = 3;
    struct SplitResult{
      bool split = false;
      int seperator = 0;
      std::unique_ptr<Bplus_Node> right;
    }
    std::unique_ptr<Bplus_Node> root;
    SplitResult insert(Bplus_Node* node, int key, Rid rid);
  public:
    Bplus_Tree();
    std::vector<Rid> search(int key) const;
    void insert(int key, Rid rid);
    std::vector<std::pair<int,Rid>> range(int low, int high) const;
};
