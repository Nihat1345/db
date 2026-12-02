#pragma once
#include "fwd.hpp"
#include <cassert>
#include <string>
#include <vector>
#include <map>
#include "record.hpp"
#include "block.hpp"



typedef std::vector<std::variant<std::string,int>> Tuple;

struct Row{
  Rid id;
  int block_id;
  Tuple tuple;
};

class Buffer{
  private:
    std::vector<char> data;
    bool is_dirty;
    std::unique_ptr<Block> block_;
    std::vector<std::shared_ptr<Record>> records;
    std::map<Rid,size_t> slot_array;
    size_t remained_area = DEFAULT_BLOCK_SIZE;
  public:
    Buffer() = default;
    void pin();
    void unpin();
    bool pinned();
    bool dirty();
    void flush();
    void assign(std::unique_ptr<Block> block);
    std::vector<char> content();
    void print_content();
    void set_int(int value, size_t offset);
    void set_string(std::string value, size_t offset);
    int get_int(size_t offset);
    std::string get_string(size_t offset);
    void add_record(std::shared_ptr<Record> record);
    std::shared_ptr<Record> get_record(std::shared_ptr<Record> record);
    void remove_record(Rid id);
    std::unique_ptr<Block> block();
    size_t record_offset(Rid rid);
    void shrink_buffer();
    void clear();
    std::optional<Row> first(std::shared_ptr<Schema> schema);
    std::optional<Row> next(Rid after,std::shared_ptr<Schema> schema);
    Tuple read_tuple(Rid id, std::shared_ptr<Schema> schema);
    int id(){ return block_->id();}
    void update_value(
        Rid id,
        std::shared_ptr<Schema> schema,
        std::string field_name,
        std::variant<std::string,int> value);
};
