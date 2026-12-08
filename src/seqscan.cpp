#include "seqscan.hpp"

SeqScan::SeqScan(std::shared_ptr<MetaData> metadata,std::shared_ptr<Buffer_Pool>pool){
  assert(pool != nullptr);
  metadata_ = metadata;
  pool_ = pool;
}
void SeqScan::init(){
  current_block_id = metadata_->first_block_id;
  current_rid = 0;
  buffer = nullptr;
}
bool SeqScan::next(std::shared_ptr<Row>&row){
  if(!row){
    throw std::runtime_error("Scan received a null row");
  }
  if(!metadata_){
    throw std::runtime_error("No metadata");
  }
  while(current_block_id<= metadata_->last_block_id){
    if(!buffer){
      BlockId* block = new BlockId(metadata_->file_name,current_block_id);
      buffer = pool_->read(block);
      auto first_row = buffer->first(metadata_->schema_);
      if(first_row){
        current_rid = first_row->id;
      }
      else current_rid = std::nullopt;
      delete block;
    }
    if(current_rid.has_value()){
      row->id = current_rid.value();
      row->block_id = current_block_id;

      row->tuple = buffer->read_tuple(current_rid.value(),metadata_->schema_);
      auto next_rid = buffer->next(current_rid.value(),metadata_->schema_)->id;
      if(next_rid){
        current_rid = next_rid;
      }
      else current_rid = std::nullopt;
      return true;
    }
    buffer.reset();
    current_block_id++;
  }
  return false;
}
void SeqScan::close(){
  buffer.reset();
  current_rid =  0;
  current_block_id = -1;
}


