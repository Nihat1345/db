#include <iostream>
#include <filesystem>
#include <fstream>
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
#include "print_table.hpp"

int main(void){
  auto pool =  std::make_shared<Buffer_Pool>();
  auto catalog = std::make_shared<Catalog>();
  if(std::filesystem::exists("catalog.db")){
    catalog->load("catalog.db");
  }
  std::string source;
  while (true) {
    std::cout << "sql> ";
    std::getline(std::cin, source);
    if (source == "exit") break;
    try {
      auto lexer = std::make_unique<Lexer>(source);
      auto parser = std::make_unique<Parser>(std::move(lexer));
      auto ast = parser->program();
      Planner planner;
      auto root = planner.plan(*ast, catalog, pool);
      if (root) {
        auto* select = dynamic_cast<Select_Statement*>(ast.get());
        auto metadata = catalog->get_table(select->table);
        std::vector<std::string> columns;
        if (select->select_all) {
          for (const auto& [name, type] : metadata->schema_->fields()) {
            columns.push_back(name);
          }
        } else {
          columns = select->columns;
        }
        auto row = std::make_shared<Row>();
        std::vector<Tuple> rows;
        root->init();
        while (root->next(row)) {
          rows.push_back(row->tuple);
        }
        root->close();
        if(select->orderby != ""){
          int index = 0;
          for(const auto& column: columns){
            if(select->orderby == column) break;
            index++;
          }
          if(select->asc){
            std::sort(rows.begin(),rows.end(),[&](const auto& a, const auto& b){
                return a[index]<b[index];
                });
          }
          else{
            std::sort(rows.rbegin(),rows.rend(),[&](const auto& a, const auto& b){
                return a[index]<b[index];
                });
          }
        }
        print_table(columns, rows);
        std::cout << rows.size() << " rows returned.\n";
      } 
    }
    catch (const std::exception& e) {
      std::cerr << "Error: " << e.what() << '\n';
    }
  }
  catalog->save("catalog.db");
  return 0;
}
