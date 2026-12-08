#include "buffer_pool.hpp"


Buffer_Pool::Buffer_Pool(){
  list.resize(BUFFER_POOL_SIZE);
  for(auto it = list.begin(); it != list.end(); it++){
    (*it) = std::make_shared<Buffer>();
  }
  size_ = 0;
}

std::shared_ptr<Record> Buffer_Pool::get_record(std::shared_ptr<Record> record){
  return buffer_[record->block_id()]->get_record(std::move(record));
}

void Buffer_Pool::assign(std::shared_ptr<Buffer> buffer, std::unique_ptr<Block> block){
  int id = block->id();
  buffer->assign(std::move(block));
  buffer_[id] = std::move(buffer);
}
void Buffer_Pool::evict(std::shared_ptr<Buffer> buffer){
  if(buffer->dirty()) buffer->flush();
  buffer->unpin();
  ptr_map.erase(buffer);
  list.erase(find(list.begin(),list.end(),buffer));
  size_--;
}

void Buffer_Pool::add(std::unique_ptr<Block> block){
  if(buffer_.find(block->id()) != buffer_.end()){
    list.splice(list.begin(),list,ptr_map[buffer_[block->id()]]);
    return;
  }
  if(size_ == BUFFER_POOL_SIZE){
    std::shared_ptr<Buffer> victim =nullptr; 
    auto it = list.end();
    while(it != list.begin()){
      it--;
      if(!(*it)->pinned()){
        victim = *it;
        break;
      }
    }
    if(victim == nullptr){
      std::cerr<<"Error all the pages are full and pinned"<<std::endl;
      std::exit(1);
    }
    if(victim->dirty()) victim->flush();
    buffer_.erase(victim->id());
    ptr_map.erase(victim);
    list.erase(it);
    size_--;
   }
  std::shared_ptr<Buffer> buffer = std::make_shared<Buffer>();
  int block_id = block->id();
  buffer->assign(std::move(block));
  buffer->pin();
  list.pop_back();
  list.push_front(buffer);
  buffer_[block_id] = buffer;
  ptr_map[buffer] = list.begin();
  size_++;
}
size_t Buffer_Pool::size(){
  return list.size();
}

void Buffer_Pool::flush(int block_id){
  buffer_[block_id]->flush();
}


std::shared_ptr<Buffer> Buffer_Pool::read(BlockId* block) {
  auto it = buffer_.find(block->id);
  if (it != buffer_.end()) {
    return it->second;
  }
  auto new_block = std::make_unique<Block>(block->file_name,block->id);
  int block_id = new_block->id();
  add(std::move(new_block));
  return buffer_.at(block_id);
}


void Buffer_Pool::add_record(std::shared_ptr<Record> record){
  std::unique_ptr<Block> block = std::make_unique<Block>(record->table_name(), record->block_id());
  add(std::move(block));
  buffer_[record->block_id()]->add_record(std::move(record));
}

void Buffer_Pool::delete_record(Rid id,int block_id,std::string table_name){
  table_name+=".db";
  std::unique_ptr<Block> block = std::make_unique<Block>(
      table_name,
      block_id
      );
  add(std::move(block));
  buffer_[block_id]->remove_record(id);
}

void Buffer_Pool::update_record(
    Rid id, 
    int block_id,
    std::string table_name,
    std::string field_name,
    std::shared_ptr<Schema> schema,
    std::variant<std::string,int> value
    ){
  table_name+=".db";
  auto it = buffer_.find(block_id);
  if(it == buffer_.end()){
    auto block = std::make_unique<Block>(table_name,block_id);
    add(std::move(block));
  }
  it->second->update_value(id,schema,field_name,value);
  it->second->flush();
}
