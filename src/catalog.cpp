#include "catalog.hpp"



void Catalog::create_table(const std::string& name, std::shared_ptr<Schema> schema, int start_block) {
  auto meta = std::make_unique<MetaData>();
  meta->table_name = name;
  meta->file_name = name+".db";
  meta->schema_ = schema;
  meta->first_block_id = start_block;
  meta->last_block_id = start_block;
  std::ofstream file(meta->file_name, std::ios::binary|std::ios::trunc);
  if(!file.is_open()){
    throw std::runtime_error("Error while creating database");
  }
  file.close();
  tables_[name] = std::move(meta);
}

std::shared_ptr<MetaData> Catalog::get_table(const std::string& name) {
    if (tables_.find(name) == tables_.end()) return nullptr;
    return tables_[name];
}

std::shared_ptr<Schema> Catalog::schema(std::string table_name){
  return tables_[table_name]->schema_;
}

Rid Catalog::allocate_rid(const std::string& table_name){
  auto metadata = get_table(table_name);
  return metadata->next_rid++;
}

void Catalog::save(const std::string& file_name) {
  std::ofstream file(file_name);
  if (!file.is_open())
    throw std::runtime_error("Cannot open catalog file.");

  file << tables_.size() << '\n';

  for (const auto& [name, metadata] : tables_) {
    file << std::quoted(metadata->table_name) << '\n';
    file << std::quoted(metadata->file_name) << '\n';

    file << metadata->first_block_id << '\n';
    file << metadata->last_block_id << '\n';
    file << metadata->next_rid << '\n';
    file << metadata->record_count << '\n';

    auto fields = metadata->schema_->fields();
    file << fields.size() << '\n';

    for (const auto& [field_name, type] : fields) {
      file << std::quoted(field_name) << ' ';

      switch (type) {
        case Field_type::VARCHAR:
            file << "VARCHAR";
            break;
        case Field_type::INT:
            file << "INT";
            break;
        default:
            throw std::runtime_error("Unsupported field type.");
      }
      file << '\n';
    }
  }
}


void Catalog::load(const std::string& file_name) {
  std::ifstream file(file_name);
  if (!file.is_open())
    throw std::runtime_error("Cannot open catalog file.");
  size_t table_count;
  if (!(file >> table_count))
    throw std::runtime_error("Invalid catalog file.");
  tables_.clear();
  for (size_t i = 0; i < table_count; i++) {
    std::string table_name;
    std::string filename;
    int first_block_id;
    int last_block_id;
    Rid next_rid;
    size_t record_count;
    size_t field_count;
    file >> std::quoted(table_name);
    file >> std::quoted(filename);
    file >> first_block_id;
    file >> last_block_id;
    file >> next_rid;
    file >> record_count;
    file >> field_count;
    if (!file)
      throw std::runtime_error("Corrupted catalog file.");
    auto schema = std::make_shared<Schema>();
    for (size_t j = 0; j < field_count; j++) {
      std::string field_name;
      std::string type;
      file >> std::quoted(field_name) >> type;
      if (type == "VARCHAR") {
        schema->add_field(field_name, Field_type::VARCHAR);
      }
      else if (type == "INT") {
        schema->add_field(field_name, Field_type::INT);
      }
      else {
        throw std::runtime_error("Unknown field type in catalog.");
      }
      if (!file)
        throw std::runtime_error("Corrupted catalog schema.");
    }
    auto meta = std::make_unique<MetaData>();
    meta->table_name = table_name;
    meta->file_name = filename;
    meta->schema_ = schema;
    meta->first_block_id = first_block_id;
    meta->last_block_id = last_block_id;
    meta->next_rid = next_rid;
    meta->record_count = record_count;
    tables_[table_name] = std::move(meta);
  }
}
