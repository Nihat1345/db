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
  schema->add_field("Salary",Field_type::INT);
  catalog->create_table("Student","Student.db",schema,4);
  std::shared_ptr<MetaData> meta = catalog->get_table("Student");
  if(!(meta== nullptr)){
    std::shared_ptr<Record> record =std::make_shared<Record>(1,"Student.db",4,schema);
    std::shared_ptr<Record> record2 = std::make_shared<Record>(2,"Student.db",4,schema);
    record2->insert_into("Name", "Maria");
    record2->insert_into("Surname", "Beckman");
    record2->insert_into("Salary",2000);
    record2->insert_into("Age", 20);
    record->insert_into("Name", "John");
    record->insert_into("Surname", "Beckman");
    record->insert_into("Age", 18);
    record->insert_into("Salary",3000);
    int id = record->block_id();
    pool->add_record(record);
    pool->add_record(record2);
    pool->flush(id);
    std::shared_ptr<Buffer> buffer = pool->read(record);
    Tuple tuple = buffer->read_tuple(record->id(),schema);
    buffer->print_content();
    for(const auto& instance: tuple){
      if(std::holds_alternative<int>(instance))
      std::cout<<std::get<int>(instance)<<std::endl;
      else std::cout<<std::get<std::string>(instance)<<std::endl;
    }
  }
  return 0;
}
