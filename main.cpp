#include <iostream>
#include "schema.hpp"
#include "record.hpp"
#include "block.hpp"
#include "buffer_pool.hpp"
#include "catalog.hpp"
#include "buffer.hpp"

int main(void){
  std::unique_ptr<Buffer_Pool> pool =  std::make_unique<Buffer_Pool>();
  std::unique_ptr<Catalog> catalog = std::make_unique<Catalog>();
  std::shared_ptr<Schema> schema = std::make_shared<Schema>();
  schema->add_field("Name",Field_type::VARCHAR);
  schema->add_field("Surname",Field_type::VARCHAR);
  schema->add_field("Age", Field_type::INT);
  catalog->create_table("Student","Student.db",schema,4);
  std::shared_ptr<MetaData> meta = catalog->get_table("Student");
  if(!(meta== nullptr)){
    std::shared_ptr<Record> record =std::make_shared<Record>(1,"Student.db",4,schema);
    std::shared_ptr<Record> record2 = std::make_shared<Record>(2,"Student.db",4,schema);
    record2->insert_into("Name", "Maria");
    record2->insert_into("Surname", "Beckman");
    record2->insert_into("Age", 20);
    record->insert_into("Name", "John");
    record->insert_into("Surname", "Beckman");
    record->insert_into("Age", 18);
    int id = record->block_id();
    pool->add_record(record);
    pool->add_record(record2);
    pool->flush(id);
    std::shared_ptr<Buffer> buffer = pool->read(record);
    buffer->print_content();
    std::cout<<buffer->get_int(buffer->record_offset(record->id())+record->offset("Age"))<<std::endl;
  }
  return 0;
}
