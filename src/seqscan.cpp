#include "seqscan.hpp"



SeqScan::SeqScan(std::shared_ptr<MetaData> metadata,std::unique_ptr<Buffer_Pool>pool){
  metadata_ = std::move(metadata);
  pool_ = std::move(pool);
}
void SeqScan::init(){
  current_block_id = metadata_->first_block_id;
  current_rid = 0;
  buffer = nullptr;
}
bool SeqScan::next(std::shared_ptr<Row>row){
  if(!row){
    throw std::runtime_error("Scan received a null row");
  }
  while(current_block_id<= metadata_->last_block_id){
    if(!buffer){
      buffer = pool_->read(current_block_id);
      current_rid = buffer->first(metadata_->schema)->id;
    }
    if(current_rid){
      row->id = current_rid;
      row->tuple = buffer->read_tuple(current_rid,metadata_->schema);
      current_rid = buffer->next(current_rid,metadata_->schema)->id;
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


