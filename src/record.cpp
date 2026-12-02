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
void Record::insert_into(std::string field_name,std::variant<std::string,int> value){
  Field_type ftype = schema_->type(field_name);
  if((ftype == Field_type::INT && std::holds_alternative<std::string>(value)) || (ftype == Field_type::VARCHAR && std::holds_alternative<int>(value))){
    std::cerr<<Field::field_to_str(schema_->type(field_name))<<" has value "<<std::get<std::string>(value)<<std::endl;
    std::cerr<<"Incorrect type"<<std::endl;
    std::exit(1);
  }
  auto field = std::make_unique<Field>(field_name,ftype);
  if(field->type() == Field_type::VARCHAR){
    field->set_value(std::get<std::string>(value));
  }
  else{
    field->set_value(std::get<int>(value));
  }
  if(field->type() == Field_type::VARCHAR){
    field->set_size(std::get<std::string>(field->value()).size());
  }
  else {
    field->set_size(sizeof(int));
  }
  auto schema_fields = schema_->fields();
  std::unordered_set<std::string> exist;
  for(const auto& f: fields){
    exist.insert(f->name());
  }
  size_t index = 0;
  for(const auto& [name,type]: schema_fields){
    if(name == field_name) break;
    if(exist.contains(name)) index++;
  }
  fields.insert(fields.begin()+index, std::move(field));
  size_ = 0;
  offset_.clear();
  for(auto& f: fields){
    size_t field_size;
    if(f->type()== Field_type::VARCHAR){
      field_size = f->size()+2;
    }
    else field_size = f->size()+1;
    offset_[f->name()] = size_;
    f->set_range(size_,size_+field_size);
    size_+= field_size;
  }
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


void Record::update_field(
    std::string field_name,
    std::variant<std::string,int> value
) {
    Field_type type = schema_->type(field_name);
    if ((type == Field_type::INT && !std::holds_alternative<int>(value)) ||
        (type == Field_type::VARCHAR && !std::holds_alternative<std::string>(value))) {
        throw std::invalid_argument("Incorrect field type");
    }

    size_t old_size = size_;

    for (auto& field : fields) {
      std::cout<<field->name()<<std::endl;
        if (field->name() == field_name) {
            if (type == Field_type::INT) {
                field->set_value(std::get<int>(value));
                field->set_size(sizeof(int));
            } else {
                field->set_value(std::get<std::string>(value));
                field->set_size(std::get<std::string>(value).size());
            }
            size_ = 0;
            offset_.clear();
            for (auto& f : fields) {
                size_t field_size =
                    f->type() == Field_type::VARCHAR
                    ? f->size() + 2
                    : f->size() + 1;

                offset_[f->name()] = size_;
                f->set_range(size_, size_ + field_size);
                size_ += field_size;
            }

            if (size_ > old_size) {
                throw std::runtime_error("Updated record exceeds allocated size");
            }

            return;
        }
    }
    // throw std::runtime_error("Field does not exist");
}
