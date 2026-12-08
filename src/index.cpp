#include "index.hpp"
IndexScan::IndexScan(
    std::shared_ptr<MetaData> metadata,
    std::shared_ptr<Buffer_Pool> pool
    ){
  metadata_ = metadata;
  pool_ = pool;
}

void IndexScan::init(){
}
bool IndexScan::next(std::shared_ptr<Row>& row){
  return row != nullptr;
}

void IndexScan::close(){
}

