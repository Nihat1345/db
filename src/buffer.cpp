#include "buffer.hpp"

void Buffer::pin(){
  block_->pin();
}
void Buffer::unpin(){
  block_->unpin();
}
bool Buffer::dirty(){
  return is_dirty;
}

void Buffer::assign(std::unique_ptr<Block> block){
  data.resize(DEFAULT_BLOCK_SIZE);
  block_ = std::move(block);
  std::ifstream file(block_->table_name(),std::ios::in| std::ios::binary);
  file.seekg(block_->id()*DEFAULT_BLOCK_SIZE,std::ios::beg);
  file.read(data.data(),data.size());
  file.close();
}


std::unique_ptr<Block> Buffer::flush(){
  for(const std::unique_ptr<Record>& record: records){
    size_t offset;
    if(slot_array.find(record->id()) != slot_array.end()){
      offset = slot_array[record->id()];
    }
    else offset = remained_area-record->size()+1;
    slot_array[record->id()]= offset;
    remained_area-=record->size()+1;
    for(const std::unique_ptr<Field>& field: record->field_array()){
      if(std::holds_alternative<int>(field->value())){
        set_int(std::get<int>(field->value()),offset+ field->start());
      }
      else set_string(std::get<std::string>(field->value()),offset+field->start());
    }
  }
  std::ofstream file(block_->table_name(), std::ios::out| std::ios::binary);
  file.seekp(DEFAULT_BLOCK_SIZE*block_->id(),std::ios::beg);
  file.write(data.data(),data.size());
  is_dirty = false;
  file.close();
  return std::move(block_);
}
std::vector<char> Buffer::content(){
  return data;
}
void Buffer::print_content(){
  std::string content(data.begin(),data.end());
  std::cout<<content<<std::endl;
}
void Buffer::set_int(int value, size_t offset){
  for(size_t i = offset; i<offset+sizeof(int); i++){
    data[i] = value& 0xFF;
    value>>=8;
  }
  is_dirty = true;
}
void Buffer::set_string(std::string value, size_t offset){
  for(size_t i = offset; i<offset+value.size(); i++){
    data[i] = value[i-offset];
  }
  data[offset+value.size()] = '\0';
  is_dirty = true;
}
int Buffer::get_int(size_t offset){
  int result = 0;
  for(size_t i = offset; i<offset+sizeof(int); i++){
    result|= (static_cast<int>(data[i]))<<((i-offset)*8);
  }
  return result;
}

std::string Buffer::get_string(size_t offset){
  std::string result = "";
  while(data[offset] != '\0'){
    result+=data[offset++];
  }
  return result;
}

void Buffer::add_record(std::unique_ptr<Record> record){
  records.push_back(std::move(record));
}



std::unique_ptr<Block> Buffer::block(){
  return std::move(block_);
}
size_t Buffer::record_offset(Rid rid){ 
  return slot_array[rid];
}
