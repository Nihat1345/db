#include <iostream>
#include "schema.hpp"
#include "record.hpp"
#include "block.hpp"
#include "buffer_pool.hpp"
#include "buffer.hpp"

int main(void){
  std::unique_ptr<Block> block = std::make_unique<Block>("Student.db",4);
  std::unique_ptr<Buffer_Pool> pool =  std::make_unique<Buffer_Pool>();
  std::shared_ptr<Schema> schema = std::make_shared<Schema>();
  schema->add_field("Name",Field_type::VARCHAR);
  schema->add_field("Surname",Field_type::VARCHAR);
  schema->add_field("Age", Field_type::INT);
  std::unique_ptr<Record> record =std::make_unique<Record>(1,"Student.db",4,schema);
  record->insert_into("Name", "John");
  record->insert_into("Surname", "Beckman");
  record->insert_into("Age", 18);
  int id = record->block_id();
  pool->add_record(std::move(record));
  pool->flush(id);
  pool->buffer(id)->print_content();
  return 0;
}
