#include "bplus_tree.hpp"
// #include <vector>
//
//
// Bplus_Tree::Bplus_Tree(){
//   root = std::make_unique<Bplus_Node>(true);
// }
//
// std::vector<BlockId> Bplus_Tree::search(int key,Bplus_Node* node){
//   int index = 0;
//   int size = node->keys.size();
//   if(node->is_leaf){
//     while(index<size && key > node->keys[index]){
//       index++;
//     }
//     if(index<size && key == node->keys[index]){
//       return node->values[key];
//     }
//     return {};
//   }
//   while(index < size  && key >= node->keys[index]){
//     index++;
//   }
//   return search(key,node->children[index]);
// }
//
// std::vector<BlockId> Bplus_Tree::search(int key){
//   return search(key, root.get());
// }
//
