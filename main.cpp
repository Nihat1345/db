#include <iostream>
#include "schema.hpp"
#include "record.hpp"
#include "block.hpp"
#include "buffer_pool.hpp"
#include "catalog.hpp"
#include "buffer.hpp"
#include "seqscan.hpp"
#include "filter.hpp"
#include "projection.hpp"
#include "parser.hpp"
#include "lexer.hpp"
#include "planner.hpp"

int main(void){
  int block_id =0;
  std::shared_ptr<Buffer_Pool> pool =  std::make_shared<Buffer_Pool>();
  std::shared_ptr<Catalog> catalog = std::make_unique<Catalog>();
  std::shared_ptr<Schema> schema = std::make_shared<Schema>();
  schema->add_field("name",Field_type::VARCHAR);
  schema->add_field("surname",Field_type::VARCHAR);
  schema->add_field("age", Field_type::INT);
  schema->add_field("salary",Field_type::INT);
  std::string table_name = "student";
  catalog->create_table(table_name,"Student.db",schema,block_id);
  std::shared_ptr<MetaData> meta = catalog->get_table("student");
  std::string source;
  while(true){
    std::cout<<"sql> ";
    std::getline(std::cin,source);
    if(source == "exit") break;
    std::unique_ptr<Lexer> lexer =std::make_unique<Lexer>(source);
    std::unique_ptr<Parser> parser = std::make_unique<Parser>(std::move(lexer));
    auto ast = parser->program();
    Planner planner;
    std::unique_ptr<Abstract_Operator> root = planner.plan(
        *ast,
        catalog,
        pool
        );
    if(root){
      auto row = std::make_shared<Row>();
      root->init();
      while(root->next(row)){
        for(const auto& value: row->tuple){
          std::visit([](const auto& v){
              std::cout<<v<<' ';
              },value);
        }
        std::cout<<'\n';
      }
    }
    else std::cout<<"Statement executed successfully"<<std::endl;
  }
  return 0;
}
