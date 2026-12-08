#pragma once

#include <cstddef>
#include <memory>
#include "fwd.hpp"
#include "catalog.hpp"
#include "buffer_pool.hpp"
#include "record.hpp"
#include "abstract_operator.hpp"
#include <cassert>
#include <optional>

class SeqScan: public Abstract_Operator{
  private:
    std::shared_ptr<MetaData> metadata_;
    std::shared_ptr<Buffer_Pool> pool_;
    int  current_block_id;
    std::optional<Rid> current_rid;
    std::shared_ptr<Buffer> buffer;
  public:
    SeqScan(std::shared_ptr<MetaData> metadata,std::shared_ptr<Buffer_Pool>pool);
    void init() override;
    bool next(std::shared_ptr<Row>&row) override;
    void close() override;
};
