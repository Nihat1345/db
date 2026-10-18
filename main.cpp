#include <iostream>
#include "schema.hpp"
#include "record.hpp"
#include "block.hpp"
#include "buffer.hpp"

int main(void){
  std::unique_ptr<Block> block = std::make_unique<Block>("Student.db",4);
  std::unique_ptr<Buffer> buffer = std::make_unique<Buffer>();
  buffer->assign(std::move(block));
  buffer->pin();
  std::shared_ptr<Schema> schema = std::make_shared<Schema>();
  schema->add_field("Name",Field_type::VARCHAR);
  schema->add_field("Surname",Field_type::VARCHAR);
  schema->add_field("Age", Field_type::INT);
  std::unique_ptr<Record> record =std::make_unique<Record>(1,schema);
  record->insert_into("Name", "John");
  record->insert_into("Surname", "Beckman");
  record->insert_into("Age", 18);
  std::unique_ptr<Record> record2 = std::make_unique<Record>(2,schema);
  record2->insert_into("Name","Maria");
  record2->insert_into("Surname","Beckman");
  record2->insert_into("Age",24);
  Rid id = record2->id();
  size_t offset = record2->offset("Age");
  buffer->add_record(std::move(record));
  buffer->add_record(std::move(record2));
  block = buffer->flush();
  buffer->assign(std::move(block));
  int marias_surname = buffer->get_int(buffer->record_offset(id)+offset);
  std::cout<<marias_surname<<std::endl;
  buffer->print_content();
  return 0;
}
