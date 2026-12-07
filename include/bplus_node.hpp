#pragma once

#include <vector>
#include <memory>
#include "record.hpp"


static const int degree = 10;
struct Key{
  std::variant<std::string,int> value;
  int block_id;
  Rid record_id;
  bool operator<(const Key& other) const{
    return std::tie(value,block_id,record_id)<std::tie(other.value,other.block_id,other.record_id);
  }
  bool operator>(const Key& other)const{
    return std::tie(value,block_id,record_id) >std::tie(other.value,other.block_id,other.record_id);
  }
  bool operator==(const Key& other)const{
    return std::tie(value,block_id,record_id) == std::tie(other.value,other.block_id,other.record_id);
  }

  bool operator>=(const Key& other)const{
    return std::tie(value,block_id,record_id)>= std::tie(other.value,other.block_id,other.record_id);
  }
  bool operator<=(const Key& other)const{
    return std::tie(value,block_id,record_id)<=std::tie(other.value,other.block_id,other.record_id);
  }
};

struct Node{
  bool is_leaf;
  std::vector<Key> keys;
  std::vector<Node*> children;
  Node* next;
  Node(bool leaf = false): is_leaf(leaf),next(nullptr){
    keys.reserve(degree);
    children.reserve(degree+1);
  }
};
