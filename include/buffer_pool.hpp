#pragma once

#include <list>
#include <map>
#include <algorithm>
#include <memory>
#include <cstddef>
#include "record.hpp"
#include "buffer.hpp"
#include "block.hpp"

const int BUFFER_POOL_SIZE = 100;


class Buffer_Pool{
  private:
    size_t size_;
    std::map<int,std::shared_ptr<Buffer>> buffer_;
    std::list<std::shared_ptr<Buffer>> list;
    std::map<std::shared_ptr<Buffer>,std::list<std::shared_ptr<Buffer>>::iterator>ptr_map;
  public:
    Buffer_Pool();
    void assign(std::shared_ptr<Buffer> buffer, std::unique_ptr<Block> block);
    void evict(std::shared_ptr<Buffer> buffer);
    void add(std::unique_ptr<Block> block);
    std::shared_ptr<Buffer> read(std::string table_name,int block_id);
    size_t size();
    void add_record(std::shared_ptr<Record> record);
    void delete_record(Rid id, int block_id, std::string table_name);
    void update_record(
        Rid id,
        int block_id,
        std::string table_name,
        std::string field_name,
        std::shared_ptr<Schema> schema,
        std::variant<std::string,int> value
        );
    std::shared_ptr<Record> get_record(std::shared_ptr<Record> record);
    void flush(int block_id);
    std::shared_ptr<Buffer> buffer(int id){return buffer_[id];}
};
