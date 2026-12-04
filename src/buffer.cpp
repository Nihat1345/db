#include "buffer.hpp"
#include <cstdint>
#include <cstring>

namespace {
  constexpr uint32_t PAGE_MAGIC = 0x80008135;
  struct PageHeader {
    uint32_t magic;
    uint32_t slot_count;
    uint32_t remained_area;
  };
  constexpr size_t SLOT_SIZE = sizeof(uint64_t) + sizeof(uint32_t);
}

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
  std::ifstream file(block_->file_name(), std::ios::in | std::ios::binary);
  if(!file.is_open())
    throw std::runtime_error("Cannot open block file");
  file.seekg(block_->id() * DEFAULT_BLOCK_SIZE, std::ios::beg);
  data.assign(DEFAULT_BLOCK_SIZE,0);
  file.read(data.data(), data.size());
  std::streamsize bytes_read = file.gcount();
  file.close();
  if(bytes_read != 0 && bytes_read != DEFAULT_BLOCK_SIZE){
    throw std::runtime_error("Incomplete page read");
  }
  PageHeader header;
  std::memcpy(&header, data.data(), sizeof(header));
  slot_array.clear();
  if(header.magic == 0){
    remained_area = DEFAULT_BLOCK_SIZE;
    return;
  }
  if(header.magic != PAGE_MAGIC)
    throw std::runtime_error("Invalid page format");
  size_t directory_end =
      sizeof(PageHeader) + header.slot_count * SLOT_SIZE;
  if(directory_end > data.size() ||
     header.remained_area > data.size() ||
     header.remained_area < directory_end){
    throw std::runtime_error("Corrupted page metadata");
  }
  size_t pos = sizeof(PageHeader);
  for(uint32_t i = 0; i < header.slot_count; i++){
    uint64_t rid;
    uint32_t offset;
    std::memcpy(&rid, data.data() + pos, sizeof(rid));
    pos += sizeof(rid);
    std::memcpy(&offset, data.data() + pos, sizeof(offset));
    pos += sizeof(offset);
    if(offset < header.remained_area || offset >= data.size())
      throw std::runtime_error("Invalid slot offset");
    slot_array[static_cast<Rid>(rid)] = offset;
  }
  remained_area = header.remained_area;
}

bool Buffer::pinned(){
  return block_->is_pinned();
}


std::shared_ptr<Record> Buffer::get_record(std::shared_ptr<Record> record){
  for(auto& r: records){
    if(r->id() == record->id()){
      return std::move(r);
    }
  }
  std::cerr<<"There is no record"<<std::endl;
  return nullptr;
}

void Buffer::flush(){
  for(const std::shared_ptr<Record>& record: records){
    size_t offset;
    auto it = slot_array.find(record->id());
    if(it != slot_array.end()){
      offset = it->second;
    }
    else{
      size_t new_offset = remained_area - record->size() - 1;

      size_t directory_end =
          sizeof(PageHeader) + (slot_array.size() + 1) * SLOT_SIZE;
      if(new_offset < directory_end){
        throw std::runtime_error("Page is full");
      }
      offset = new_offset;
      slot_array[record->id()] = offset;
      remained_area = offset;
    }
    for(const std::unique_ptr<Field>& field: record->field_array()){
      if(offset + field->start() > data.size()){
        std::cerr<<"Out of bounds"<<std::endl;
      }
      if(std::holds_alternative<int>(field->value()))
        set_int(std::get<int>(field->value()),offset+field->start());
      else
        set_string(std::get<std::string>(field->value()),offset+field->start());
    }
  }
  PageHeader header{
    PAGE_MAGIC,
    static_cast<uint32_t>(slot_array.size()),
    static_cast<uint32_t>(remained_area)
  };
  std::memcpy(data.data(), &header, sizeof(header));
  size_t pos = sizeof(PageHeader);
  for(const auto& [rid, offset] : slot_array){
    uint64_t disk_rid = static_cast<uint64_t>(rid);
    uint32_t disk_offset = static_cast<uint32_t>(offset);
    std::memcpy(data.data() + pos, &disk_rid, sizeof(disk_rid));
    pos += sizeof(disk_rid);
    std::memcpy(data.data() + pos, &disk_offset, sizeof(disk_offset));
    pos += sizeof(disk_offset);
  }
  assert(block_ != nullptr);
  std::ofstream file(block_->file_name(), std::ios::in | std::ios::out | std::ios::binary);
  if(!file.is_open())
    throw std::runtime_error("Cannot open block file");
  file.seekp(DEFAULT_BLOCK_SIZE * block_->id(), std::ios::beg);
  file.write(data.data(), data.size());
  if(!file)
    throw std::runtime_error("Failed to write block");

  is_dirty = false;
  file.close();
}
std::vector<char> Buffer::content(){
  return data;
}
void Buffer::print_content(){
  std::vector<std::string> asciiRepresentation(data.size(), ".");
  size_t cursor = 0;
  while (cursor < data.size()) {
      char tag = data[cursor];
      if (tag == 'S') {
          size_t s_idx = cursor + 1;
          while (s_idx < data.size() && data[s_idx] != '\0') {
              unsigned char ch = static_cast<unsigned char>(data[s_idx]);
              if (std::isprint(ch)) {
                  asciiRepresentation[s_idx] = std::string(1, ch);
              } else {
                  asciiRepresentation[s_idx] = ".";
              }
              s_idx++;
          }
          if (s_idx < data.size()) {
              asciiRepresentation[s_idx] = "."; // \0 için nokta
          }
          cursor = (s_idx < data.size()) ? s_idx + 1 : data.size();
      } 
      else if (tag == 'I' && cursor + 4 < data.size()) {
          int val;
          std::memcpy(&val, &data[cursor + 1], sizeof(int));
          
          if (val >= 0 && val < 100000) {
              asciiRepresentation[cursor] = std::to_string(val);
              asciiRepresentation[cursor + 1] = "";
              asciiRepresentation[cursor + 2] = "";
              asciiRepresentation[cursor + 3] = "";
              asciiRepresentation[cursor + 4] = "";
          } else {
              asciiRepresentation[cursor] = "I";
          }
          cursor += 5;
      } 
      else {
          unsigned char ch = static_cast<unsigned char>(data[cursor]);
          if (std::isprint(ch)) {
              asciiRepresentation[cursor] = std::string(1, ch);
          } else {
              asciiRepresentation[cursor] = ".";
          }
          cursor++;
      }
  }
  for (size_t i = 0; i < data.size(); i += 16) {
      std::printf("%04zX   | ", i);
      for (size_t j = 0; j < 16; ++j) {
          if (i + j < data.size()) {
              std::printf("%02X ", static_cast<unsigned char>(data[i + j]));
          } else {
              std::printf("   ");
          }
      }
      std::printf("| ");
      size_t printed_chars = 0;
      for (size_t j = 0; j < 16; ++j) {
          if (i + j < data.size()) {
              std::cout << asciiRepresentation[i + j];
              printed_chars += asciiRepresentation[i + j].length();
          }
      }
      long padding = 16 - static_cast<long>(printed_chars);
      if (padding > 0) {
          std::cout << std::string(padding, ' ');
      }
      std::cout << std::endl;
  }
}

void Buffer::shrink_buffer(){
  size_t last =DEFAULT_BLOCK_SIZE;
  for(auto& record: records){
    size_t roffset = last-record->size()-1;
    for(auto& field : record->field_array()){
      if(field->type() == Field_type::INT){
        set_int(std::get<int>(field->value()),roffset+field->start());
      }
      else set_string(std::get<std::string>(field->value()),roffset+field->start());
    }
    slot_array[record->id()] = roffset;
    last = roffset;
  }
}

void Buffer::set_int(int value, size_t offset){
  if(remained_area>sizeof(int) && offset<sizeof(int)){
    shrink_buffer();
  }
  data[offset] = 'I';
  offset++;
  for(size_t i = offset; i<offset+sizeof(int); i++){
    data[i] = value& 0xFF;
    value>>=8;
  }
  is_dirty = true;
}
void Buffer::set_string(std::string value, size_t offset){
  if(remained_area>value.size() && offset<value.size()){
    shrink_buffer();
  }
  data[offset] = 'S';
  offset++;
  for(size_t i = offset; i<offset+value.size(); i++){
    data[i] = value[i-offset];
  }
  data[offset+value.size()] = '\0';
  is_dirty = true;
}
int Buffer::get_int(size_t offset){
  offset++;
  uint32_t result = 0;
  for(size_t i = offset; i<offset+sizeof(int); i++){
    result|= (static_cast<uint32_t>(static_cast<unsigned char>(data[i])))<<((i-offset)*8);
  }
  return static_cast<int>(result);
}

std::string Buffer::get_string(size_t offset){
  offset++;
  std::string result = "";
  while(data[offset] != '\0'){
    result+=data[offset++];
  }
  return result;
}

void Buffer::add_record(std::shared_ptr<Record> record){
  records.push_back(std::move(record));
}
void Buffer::remove_record(Rid id){
  if(slot_array.find(id) != slot_array.end()){
    slot_array.erase(id);
  }
  else{
    std::cout<<"There is not a Record with "<<id<<std::endl;
  }
  std::erase_if(records,[&](std::shared_ptr<Record>& record){
      return record->id() == id;
      });
}


std::unique_ptr<Block> Buffer::block(){
  return std::move(block_);
}
size_t Buffer::record_offset(Rid rid){ 
  return slot_array[rid];
}

void Buffer::clear(){
  data.clear();
  data.resize(DEFAULT_BLOCK_SIZE);
}



std::optional<Row> Buffer::first(std::shared_ptr<Schema> schema){
  if(slot_array.empty()){
    std::cerr<<"Table is empty"<<std::endl;
    return std::nullopt;
  }
  Row row;
  row.id = slot_array.begin()->first;
  row.tuple = read_tuple(row.id,std::move(schema));
  return row;
}
std::optional<Row> Buffer::next(Rid after,std::shared_ptr<Schema>schema){
  auto it = slot_array.upper_bound(after);
  if(it == slot_array.end()) return std::nullopt;
  Row row;
  row.id = it->first;
  row.tuple = read_tuple(row.id,std::move(schema));
  return row;
}


Tuple Buffer::read_tuple(Rid id, std::shared_ptr<Schema> schema){
  Tuple t;
  size_t pos = record_offset(id);
  for(const auto& [name,type]: schema->fields()){
    if(type == Field_type::INT){
      t.push_back(get_int(pos));
      pos+=sizeof(int)+1;
    }
    else{
      std::string str = get_string(pos);
      pos+=str.size()+2;
      t.push_back(std::move(str));
    }
  }
  return t;
}

void Buffer::update_value(
    Rid id,
    std::shared_ptr<Schema> schema,
    std::string field_name,
    std::variant<std::string, int> value
) {
    size_t pos = record_offset(id);
    for (const auto& [name, type] : schema->fields()) {
      if (name == field_name) {
        if (type == Field_type::INT) {
          if (!std::holds_alternative<int>(value))
            throw std::invalid_argument("Incorrect field type");

          set_int(std::get<int>(value), pos);
          } else {
            if (!std::holds_alternative<std::string>(value))
              throw std::invalid_argument("Incorrect type");

            const auto& new_value = std::get<std::string>(value);
            std::string old_value = get_string(pos);

            if (new_value.size() > old_value.size())
              throw std::runtime_error("New VARCHAR value is too large");
            set_string(new_value, pos);
          }
          is_dirty = true;
          return;
      }
      if (type == Field_type::INT) {
          pos += sizeof(int) + 1;
      } else {
          std::string str = get_string(pos);
          pos += str.size() + 2;
      }
    }
  throw std::runtime_error("Field does not exist");
}

