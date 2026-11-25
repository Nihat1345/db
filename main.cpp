#include <iostream>
#include "schema.hpp"
#include "record.hpp"
#include "block.hpp"
#include "buffer_pool.hpp"
#include "catalog.hpp"
#include "buffer.hpp"
#include "seqscan.hpp"

int main(void){
  int block_id =0;
  std::unique_ptr<Buffer_Pool> pool =  std::make_unique<Buffer_Pool>();
  std::unique_ptr<Catalog> catalog = std::make_unique<Catalog>();
  std::shared_ptr<Schema> schema = std::make_shared<Schema>();
  schema->add_field("Name",Field_type::VARCHAR);
  schema->add_field("Surname",Field_type::VARCHAR);
  schema->add_field("Age", Field_type::INT);
  schema->add_field("Salary",Field_type::INT);
  catalog->create_table("Student","Student.db",schema,block_id);
  std::shared_ptr<MetaData> meta = catalog->get_table("Student");
  if(!(meta== nullptr)){
    std::shared_ptr<Record> record =std::make_shared<Record>(1,"Student.db",block_id,schema);
    std::shared_ptr<Record> record2 = std::make_shared<Record>(2,"Student.db",block_id,schema);
    record2->insert_into("Surname", "Beckman");
    record2->insert_into("Name", "Maria");
    record2->insert_into("Salary",2000);
    record->insert_into("Surname", "Beckman");
    record->insert_into("Name", "John");
    record2->insert_into("Age", 20);
    record->insert_into("Age", 18);
    record->insert_into("Salary",3000);
    int id = record->block_id();
    pool->add_record(record);
    pool->add_record(record2);
    pool->flush(id);
    std::unique_ptr<SeqScan> scan = std::make_unique<SeqScan>(meta,std::move(pool));
    scan->init();
    std::shared_ptr<Row> row = std::make_shared<Row>();
    while(scan->next(row)){
      for(const auto& value: row->tuple){
        if(std::holds_alternative<std::string>(value)){
          std::cout<<std::get<std::string>(value)<<" ";
        }
        else std::cout<<std::get<int>(value)<<" ";
      }
      std::cout<<std::endl;
    }
  }
  return 0;
}
