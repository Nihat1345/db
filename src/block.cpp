#include "block.hpp"

Block::Block(std::string file_name){
  file_name_ = file_name;
  file_size_ = std::filesystem::file_size(file_name_);
  Block::append();
  block_size_ = DEFAULT_BLOCK_SIZE;
  block_number_ = file_size_/block_size_;
  next_ = nullptr;
}
Block::Block(std::string file_name, size_t block_number){
  block_size_ = DEFAULT_BLOCK_SIZE;
  next_ = nullptr;
  file_name_ = file_name;
  block_number_ = block_number;
  file_size_ = std::filesystem::file_size(file_name_);
  while(file_size_<block_number_*block_size_){
    Block::append();
    file_size_ = std::filesystem::file_size(file_name_);
  }
}
size_t Block::id(void){
  return block_number_;
}
std::string Block::table_name(void){
  return file_name_.substr(0,file_name_.size()-3);
}

std::string Block::file_name(){
  return file_name_;
}

void Block::append(void){
  std::vector<char> padding(DEFAULT_BLOCK_SIZE);
  std::ofstream file(file_name_, std::ios::app| std::ios::binary);
  file.seekp(std::ios::end);
  if(!file.write(padding.data(),padding.size())){
    std::cerr<<"Unable to write to file"<<std::endl;
    std::exit(1);
  }
  file_size_+=DEFAULT_BLOCK_SIZE;
  file.close();
}
size_t Block::file_size(){
  return file_size_;
}
bool Block::is_pinned(){
  return pin_count>0;
}

void Block::pin(){
  pin_count++;
}
void Block::unpin(){
  pin_count--;
}

std::unique_ptr<Block> Block::next(){
  return std::move(next_);
}
