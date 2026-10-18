#include "field.hpp"


Field::Field(std::string field_name,Field_type type){
  start_ = 0;
  end_ = 0;
  field_name_ = field_name;
  type_ = type;
  switch(type){
    case INT: size_ = 4; break;
    case CHAR: size_ = 1; break;
    case REAL: size_ = 4; break;
    case VARCHAR: size_ = 50; break;
  }
}
Field::Field(std::string field_name,Field_type type,size_t size){
  start_ = 0;
  end_ = 0;
  field_name_ = field_name;
  type_ = type;
  size_ = size;
}
std::string Field::field_to_str(Field_type type){
  switch(type){
    case INT: return "INT";
    case CHAR: return "CHAR";
    case REAL: return "REAL";
    case VARCHAR: return "VARCHAR";
    default: return "UNKNOWN";
  }
}
Field_type Field::type(){
  return type_;
}
size_t Field::size(){
  return size_;
}
void Field::set_range(size_t start,size_t end){
  start_ = start;
  end_ = end;
}
size_t Field::start(){ 
  return start_;
}
size_t Field::end(){ 
  return end_;
}
void Field::set_value(std::variant<int,std::string> value){
  value_ = value;
}
std::variant<int,std::string> Field::value(){ 
  return value_;
}
