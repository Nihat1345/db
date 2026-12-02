#pragma once

#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <memory>
#include "schema.hpp"
#include "record.hpp"

struct MetaData{
    std::string table_name;
    std::string file_name;
    std::shared_ptr<Schema> schema_;
    int first_block_id; 
    int last_block_id; 
    Rid next_rid = 0;
    size_t record_count = 0;
};

class Catalog {
  private:
    std::unordered_map<std::string, std::shared_ptr<MetaData>> tables_;
  public:
    Catalog() = default;
    void create_table(const std::string& name, std::shared_ptr<Schema> schema, int start_block);
    std::shared_ptr<MetaData> get_table(const std::string& name);
    std::shared_ptr<Schema> schema(std::string table_name);
    Rid allocate_rid(const std::string& table_name);
    void save(const std::string& file_name);
    void load(const std::string& file_name);
};


