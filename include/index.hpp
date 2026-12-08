#pragma once 
#include <memory>
#include "buffer.hpp"
#include "buffer_pool.hpp"
#include "abstract_operator.hpp"
#include "catalog.hpp"

class IndexScan: public Abstract_Operator{
  private:
    std::unique_ptr<Abstract_Operator> child;
    std::shared_ptr<Buffer_Pool> pool_;
    std::shared_ptr<MetaData> metadata_;
    int current_block_id;
    std::optional<Rid> current_rid;
    std::shared_ptr<Buffer> buffer;
  public:
    IndexScan(
        std::shared_ptr<MetaData> metadata,
        std::shared_ptr<Buffer_Pool> pool
        );
    void init() override;
    bool next(std::shared_ptr<Row>& row) override;
    void close() override;
};

