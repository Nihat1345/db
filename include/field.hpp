#pragma once 
#include "fwd.hpp"
#include <string>
#include <iostream>
#include <variant>


typedef enum{
  INT,
  CHAR,
  VARCHAR,
  REAL
}Field_type;

class Field{
  private:
    Field_type type_;
    size_t size_;
    std::string field_name_;
    size_t start_;
    size_t end_;
    std::variant<int,std::string> value_;
  public:
    Field(std::string field_name,Field_type type);
    Field(std::string field_name,Field_type type,size_t size);
    static std::string field_to_str(Field_type type);
    std::string name(){ return field_name_;}
    Field_type type();
    size_t size();
    void set_range(size_t start, size_t end);
    size_t start(); 
    size_t end();
    void set_value(std::variant<int,std::string> value);
    std::variant<int,std::string> value();
};

