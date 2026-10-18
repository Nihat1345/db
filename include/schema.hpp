#pragma once 

#include "fwd.hpp"
#include "field.hpp"
#include <map>
#include <string>


class Schema{
  private:
    std::map<std::string,Field_type> fields;
  public:
    Schema() = default;
    void add_field(std::string field_name,Field_type type);
    Field_type type(std::string field_name);
};
