#include "schema.hpp"

void Schema::add_field(std::string field_name,Field_type type){
  fields[field_name] = type;
}
Field_type Schema::type(std::string field_name){
  return fields[field_name];
}
