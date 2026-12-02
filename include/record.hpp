#pragma once
#include "fwd.hpp"
#include <cstddef>
#include <string>
#include "schema.hpp"
#include <memory>
#include <vector>
#include <map>
#include <ranges>
#include "field.hpp"
#include <unordered_set>


typedef size_t Rid;

class Record{
  private:
    Rid id_;
    std::string table_name_;
    int block_id_;
    std::shared_ptr<Schema> schema_;
    std::map<std::string,size_t>offset_;
    std::vector<std::unique_ptr<Field>> fields;
    size_t size_ = 0;
  public:
    Record(
        Rid id,
        std::string table_name,
        int block_id, 
        std::shared_ptr<Schema> schema
        );
    Rid id();
    int block_id();
    void insert_into(std::string field_name,std::variant<std::string,int> value);
    void delete_value(std::string field_name);
    size_t offset(std::string field_name);
    size_t size();
    std::vector<std::unique_ptr<Field>> field_array();
    std::string table_name();
    void update_field(std::string field_name,std::variant<std::string,int> value);
    friend class Buffer;
};
