#pragma once 

#include "fwd.hpp"
#include <vector>
#include "field.hpp"
#include <map>
#include <string>


class Schema{
  private:
    std::vector<std::pair<std::string,Field_type>> fields_;
    std::map<std::string,Field_type> type_;
  public:
    Schema() = default;
    void add_field(std::string field_name,Field_type type);
    Field_type type(std::string field_name);
    std::vector<std::pair<std::string,Field_type>> fields(){
      return fields_;
    }
};
