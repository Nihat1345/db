#pragma once 
#include "fwd.hpp"
#include <fstream>
#include <vector>
#include <iostream>
#include <filesystem>



struct BlockId{
  std::string file_name;
  size_t id;
};

static const long long DEFAULT_BLOCK_SIZE = 4096;

class Block{
  private:
    size_t block_size_;
    std::string file_name_;
    size_t block_number_;
    size_t file_size_;
    size_t pin_count;
    std::unique_ptr<Block> next_;
    void append(void);
  public:
    Block(std::string file_name);
    Block(std::string file_name, size_t block_number); 
    void pin();
    void unpin();
    size_t id(void);
    std::string table_name(void);
    std::string file_name();
    size_t file_size();
    bool is_pinned();
    std::unique_ptr<Block> next();

};
