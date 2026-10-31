#include "catalog.hpp"



void Catalog::create_table(const std::string& name, const std::string& file, std::shared_ptr<Schema> schema, int start_block) {
  auto meta = std::make_unique<MetaData>();
  meta->table_name = name;
  meta->file_name = file;
  meta->schema = schema;
  meta->first_block_id = start_block;
  meta->last_block_id = start_block;

  tables_[name] = std::move(meta);
}

std::shared_ptr<MetaData> Catalog::get_table(const std::string& name) {
    if (tables_.find(name) == tables_.end()) return nullptr;
    return tables_[name];
}
