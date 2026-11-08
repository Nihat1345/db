#include "schema.hpp"

void Schema::add_field(std::string field_name,Field_type type){
  fields_.push_back(std::make_pair(field_name,type));
  type_[field_name] = type;
}
Field_type Schema::type(std::string field_name){
  return type_[field_name];
}
