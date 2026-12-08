#include "planner.hpp"

std::unique_ptr<Abstract_Operator> Planner::plan(
    Statement& statement,
    std::shared_ptr<Catalog> catalog,
    std::shared_ptr<Buffer_Pool> pool
    ){
  if(auto select = dynamic_cast<Select_Statement*>(&statement)){
    auto metadata = catalog->get_table(select->table);
    if(!metadata){
      throw std::runtime_error("Invalid table name table does not exist.");
    }
    std::unique_ptr<Abstract_Operator> root = std::make_unique<SeqScan>(
        metadata,
        pool
        );

    if(select->where){
      root = std::make_unique<Filter>(
          std::move(root),
          metadata->schema_,
          std::move(select->where)
          );
    }
    if(!select->select_all){
      root = std::make_unique<Projection>(
          std::move(root),
          metadata->schema_,
          select->columns
          );
    }
    return root;
  }
  else if(auto insert = dynamic_cast<Insert_Statement*>(&statement)){
    auto metadata = catalog->get_table(insert->table);
    if(!metadata){
      throw std::runtime_error("Table does not exist");
    }
    Rid rid = catalog->allocate_rid(insert->table);
    auto record = std::make_shared<Record>(
        rid,
        metadata->file_name,
        metadata->last_block_id,
        metadata->schema_
        );
    if(insert->columns.size() == 0){
      int index =0;
      for(const auto& [value,type]: metadata->schema_->fields()){
        if((type == Field_type::INT && std::holds_alternative<int>(insert->values[index])) || 
            (type == Field_type::VARCHAR && std::holds_alternative<std::string>(insert->values[index]))
            ){
          record->insert_into(value, insert->values[index]);
        }
        else{
          throw std::runtime_error("Mismatched type and field");
        }
        index++;
      }
    }
    else if(insert->columns.size() != insert->values.size()){
      throw std::runtime_error("Mismatched number of values");
    }
    else{
      for(size_t i = 0; i<insert->columns.size(); i++){
        record->insert_into(insert->columns[i],insert->values[i]);
      }
    }
    pool->add_record(record);
    pool->flush(record->block_id());
    metadata->record_count++;
    return nullptr;
  }
  else if(auto del = dynamic_cast<Delete_Statement*>(&statement)){
    auto metadata = catalog->get_table(del->table);
    if(!metadata){
      throw std::runtime_error("Missing metadata");
    }
    std::unique_ptr<Abstract_Operator> root = std::make_unique<SeqScan>(
        metadata,
        pool
        );
    if(del->where){
      root = std::make_unique<Filter>(
          std::move(root),
          metadata->schema_,
          std::move(del->where)
          );
    }
    root->init();
    auto row = std::make_shared<Row>();
    std::vector<std::pair<Rid,int>> deleted_records;
    while(root->next(row)){
      deleted_records.push_back({row->id,row->block_id});
    }
    root->close();
    for(const auto& record: deleted_records){
      pool->delete_record(record.first,record.second,del->table);
    }
    metadata->record_count-=deleted_records.size();
    std::cout<<deleted_records.size()<< " rows affected."<<std::endl;
    return nullptr;
  }
  else if(auto update = dynamic_cast<Update_Statement*>(&statement)){
    auto metadata = catalog->get_table(update->table);
    if(!metadata){
      throw std::runtime_error("Table does not exist");
    }
    std::unique_ptr<Abstract_Operator> root = std::make_unique<SeqScan>(
        metadata,
        pool
        );
    if(update->where){
      root = std::make_unique<Filter>(
          std::move(root),
          metadata->schema_,
          std::move(update->where)
          );
    }
    root->init();
    auto row = std::make_shared<Row>();
    int count= 0;
    while(root->next(row)){
      for(int index = 0; index<(int)update->columns.size(); index++){
        pool->update_record(row->id,row->block_id,update->table,update->columns[index],metadata->schema_,update->values[index]);
      }
      count++;
    }
    std::cout<<count<<" rows affected."<<std::endl;
    return nullptr;
  }
  else if(auto index = dynamic_cast<Index_Statement*>(&statement)){

    auto metadata = catalog->get_table(index->table);
    if(metadata == nullptr){
      throw std::runtime_error("There is no metadata");
    }
    std::unique_ptr<Abstract_Operator> root = std::make_unique<IndexScan>(
        metadata,
        pool
        );
  }
  else if(auto create = dynamic_cast<Create_Statement*>(&statement)){
    if(catalog->get_table(create->table)){
      throw std::runtime_error("Table already exist");
    }
    auto schema = std::make_shared<Schema>();
    for(int pindex = 0;pindex<(int)create->columns.size(); pindex++){
      if(create->types[pindex] == "int"){
        schema->add_field(create->columns[pindex],Field_type::INT);
      }
      else schema->add_field(create->columns[pindex],Field_type::VARCHAR);
    }
    catalog->create_table(create->table,schema,0);
    catalog->save("catalog.db");
  }
  return nullptr;
}
