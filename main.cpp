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
#include "print_table.hpp"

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
  catalog->create_table(table_name,"student.db",schema,block_id);
  std::shared_ptr<MetaData> meta = catalog->get_table("student");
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
          print_table(columns, rows);
          std::cout << rows.size() << " rows returned.\n";
      } else {
          std::cout << "Statement executed successfully\n";
      }
    }
    catch (const std::exception& e) {
      std::cerr << "Error: " << e.what() << '\n';
    }
  }
  return 0;
}
