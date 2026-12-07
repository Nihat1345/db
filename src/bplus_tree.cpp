#include "bplus_tree.hpp"
#include <vector>

Tree::Tree(){
  root = nullptr;
}
bool Tree::search(Key key){
  Node* current = root;
  while(current != nullptr){
    int index = std::lower_bound(current->keys.begin(), current->keys.end(), key)-current->keys.begin();
    if(current->is_leaf)
      return (index<(int)current->keys.size() && current->keys[index] == key);
    if(index <(int)current->keys.size()&&  current->keys[index] == key){
      index++;
    }
    current = current->children[index];
  }
  return false;
}
std::vector<Key> Tree::range(Key low, Key high){
  std::vector<Key> result;
  if(root == nullptr || high>low) return result;
  Node* current = root;
  while(!current->is_leaf){
    int index = std::lower_bound(current->keys.begin(),current->keys.end(),low) - current->keys.begin();
    if(index<(int)current->keys.size() && current->keys[index] == low) index++;
    current = current->children[index];
  }
  while(current != nullptr){
    for(const Key& key: current->keys){
      if(key>=low && key<=high){
        result.push_back(key);
      }
      if(key>high){
        return result;
      }
    }
    current = current->next;
  }
  return result;
}

void Tree::insert(Key key){
  if(root == nullptr){
    root = new Node(true);
    root->keys.push_back(key);
  }
  else{
    if(root->keys.size() == 2*degree-1){
      Node* node = new Node();
      node->children.push_back(root);
      split_child(node,0,root);
      root = node;
    }
    insert_non_full(root,key);
  }
}
void Tree::remove(Key key){
  if(root == nullptr) return;
  remove(root,key);
  if(root->keys.empty() && !root->is_leaf){
    Node* node = root;
    root = *root->children.begin();
    delete node;
  }
}


void Tree::split_child(Node* parent, int index, Node* child){
  Node* node = new Node(child->is_leaf);
  parent->children.insert(parent->children.begin()+index+1, node);
  parent->keys.insert(parent->keys.begin()+index,child->keys[degree-1]);
  node->keys.assign(child->keys.begin()+degree,child->keys.end());
  child->keys.resize(degree-1);
  if(!child->is_leaf){
    node->children.assign(child->children.begin()+degree,child->children.end());
    child->children.resize(degree);
  }
  else{
    node->next = child->next;
    child->next = node;
  }
}
void Tree::insert_non_full(Node* node, Key key){
  if(node->is_leaf){
    node->keys.insert(std::upper_bound(node->keys.begin(),node->keys.end(),key),key);
  }
  else{
    int index = node->keys.size()-1;
    while(index>=0 && key<node->keys[index]){
      index--;
    }
    index++;
    if(node->children[index]->keys.size() == 2*degree-1){
      split_child(node,index,node->children[index]);
      if(key>node->keys[index]) index++;
    }
    insert_non_full(node->children[index],key);
  }
}
void Tree::remove(Node* node, Key key){
    if (node->is_leaf) {
        auto it = std::find(node->keys.begin(), node->keys.end(),
                       key);
        if (it != node->keys.end()) {
            node->keys.erase(it);
        }
    }
    else {
        int idx = lower_bound(node->keys.begin(),
                              node->keys.end(), key)
                  - node->keys.begin();
        if (idx < (int)node->keys.size()
            && node->keys[idx] == key) {
            if (node->children[idx]->keys.size() >= degree) {
                Node* predNode = node->children[idx];
                while (!predNode->is_leaf) {
                    predNode = predNode->children.back();
                }
                Key pred = predNode->keys.back();
                node->keys[idx] = pred;
                remove(node->children[idx], pred);
            }
            else if (node->children[idx + 1]->keys.size()
                     >= degree) {
                Node* succNode = node->children[idx + 1];
                while (!succNode->is_leaf) {
                    succNode = succNode->children.front();
                }
                Key succ = succNode->keys.front();
                node->keys[idx] = succ;
                remove(node->children[idx + 1], succ);
            }
            else {
                merge(node, idx);
                remove(node->children[idx], key);
            }
        }
        else {
            if (node->children[idx]->keys.size() < degree) {
                if (idx > 0
                    && node->children[idx - 1]->keys.size()
                           >= degree) {
                    borrow_from_next(node, idx);
                }
                else if (idx <(int)node->children.size() - 1
                         && node->children[idx + 1]
                                    ->keys.size()
                                >= degree) {
                    borrow_from_next(node, idx);
                }
                else {
                    if (idx <(int)node->children.size() - 1) {
                        merge(node, idx);
                    }
                    else {
                        merge(node, idx - 1);
                    }
                }
            }
            remove(node->children[idx], key);
        }
    }
}
void Tree::borrow_from_prev(Node* node, int index){
    Node* child = node->children[index];
    Node* sibling = node->children[index - 1];
    child->keys.insert(child->keys.begin(),
                       node->keys[index - 1]);
    node->keys[index - 1] = sibling->keys.back();
    sibling->keys.pop_back();

    if (!child->is_leaf) {
        child->children.insert(child->children.begin(),
                               sibling->children.back());
        sibling->children.pop_back();
    }
}
void Tree::borrow_from_next(Node* node, int index){
    Node* child = node->children[index];
    Node* sibling = node->children[index + 1];

    child->keys.push_back(node->keys[index]);
    node->keys[index] = sibling->keys.front();
    sibling->keys.erase(sibling->keys.begin());

    if (!child->is_leaf) {
        child->children.push_back(
            sibling->children.front());
        sibling->children.erase(sibling->children.begin());
    }
}
void Tree::merge(Node* node, int index ){
    Node* child = node->children[index];
    Node* sibling = node->children[index + 1];

    child->keys.push_back(node->keys[index]);
    child->keys.insert(child->keys.end(),
                       sibling->keys.begin(),
                       sibling->keys.end());
    if (!child->is_leaf) {
        child->children.insert(child->children.end(),
                               sibling->children.begin(),
                               sibling->children.end());
    }

    node->keys.erase(node->keys.begin() + index);
    node->children.erase(node->children.begin() + index
                         + 1);

    delete sibling;
}
