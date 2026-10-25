#include "record.hpp"
#include "block.hpp"
#include "schema.hpp"
#include "field.hpp"


Record::Record(Rid id,std::string table_name,int block_id, std::shared_ptr<Schema> schema){
  block_id_ = block_id;
  table_name_ =table_name;
  id_ = id;
  schema_ =schema;
}

int Record::block_id(){
  return block_id_;
}
Rid Record::id(){
  return id_;
}
void Record::insert_into(std::string field_name,std::variant<int,std::string> value){
  std::unique_ptr<Field> field = std::make_unique<Field>(field_name,schema_->type(field_name));
  if((schema_->type(field_name) == Field_type::INT && std::holds_alternative<std::string>(value)) || (schema_->type(field_name) == Field_type::VARCHAR && std::holds_alternative<int>(value))){
    std::cerr<<Field::field_to_str(schema_->type(field_name))<<" has value "<<std::get<std::string>(value)<<std::endl;
    std::cerr<<"Incorrect type"<<std::endl;
    std::exit(1);
  }
  field->set_value(value);
  if(field->type() == Field_type::VARCHAR){
    field->set_size(std::get<std::string>(field->value()).size());
  }
  else field->set_size(sizeof(int));
  if(fields.empty()){
    offset_[field_name] = 0;
    field->set_range(0,field->size()+1);
  }
  else{
    size_t start = fields.back()->end()+1;
    size_t end = start+field->size()+2;
    offset_[field_name] = start;
    field->set_range(start,end);
  }
  size_+=field->size()+2;
  fields.push_back(std::move(field));
}

void Record::delete_value(std::string field_name){
  size_t first = offset_[field_name];
  std::erase_if(fields,[&](auto& field){return field->start() == first;});
}

size_t Record::offset(std::string field_name){
  if(offset_.find(field_name) != offset_.end())
  return offset_[field_name];
  else{
    std::cerr<<"There is not a instance of "<<field_name<<std::endl;
    std::exit(1);
  }
}
size_t Record::size(){
  return size_;
}
std::vector<std::unique_ptr<Field>> Record::field_array(){ 
  return std::move(fields);
}


std::string Record::table_name(){
  return table_name_;
}
