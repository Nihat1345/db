#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "schema.hpp"

struct MetaData{
    std::string table_name;
    std::string file_name;
    std::shared_ptr<Schema> schema;
    int first_block_id; 
    int last_block_id; 
};

class Catalog {
  private:
    std::unordered_map<std::string, std::shared_ptr<MetaData>> tables_;

  public:
    Catalog() = default;
    void create_table(const std::string& name, const std::string& file, std::shared_ptr<Schema> schema, int start_block);
    std::shared_ptr<MetaData> get_table(const std::string& name);
};


