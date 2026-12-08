#include "projection.hpp"

Projection::Projection(
    std::unique_ptr<Abstract_Operator> child,
    std::shared_ptr<Schema> schema,
    std::vector<std::string> fields
    ): child_(std::move(child)),schema_(std::move(schema)),fields_(fields){
  
  for(int i = 0; i<(int)fields.size(); i++){
    int index = 0;
    bool found = false;
    for(const auto& [name,type]: schema_->fields()){
      if(fields[i] == name){
        indices_.push_back(index);
        found = true;
        break;
      }
      index++;
    }
    if(!found){
      throw std::invalid_argument("Unknown projection field"+ fields[i]);
    }
  }
}
void Projection::init(){
  child_->init();
}
bool Projection::next(std::shared_ptr<Row>& row){
  if(!child_->next(row)){
    return false;
  }
  Tuple projected;
  for(size_t index: indices_){
    projected.push_back(row->tuple[index]);
  }
  row->tuple = std::move(projected);
  return true;
}
void Projection::close(){
  child_->close();
}
