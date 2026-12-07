#pragma once
#include <memory>
#include <algorithm>
#include <vector>
#include "bplus_node.hpp"

class Tree{
  private:
    Node* root;
    void split_child(Node* parent, int index, Node* child);
    void insert_non_full(Node* node, Key key);
    void borrow_from_prev(Node* node, int index);
    void borrow_from_next(Node* node, int index);
    void remove(Node* node, Key key);
    void merge(Node* node ,int index);
  public:
    Tree();
    bool search(Key key);
    void insert(Key key);
    void remove(Key key);
    std::vector<Key> range(Key lower, Key upper);
};
