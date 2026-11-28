#include "filter.hpp"

Filter::Filter(
    std::unique_ptr<Abstract_Operator> child,
    std::shared_ptr<Schema> schema,
    Condition condition
    ): child_(std::move(child)),schema_(std::move(schema)),condition_(std::move(condition)),column_index(0){
    if(!this->child_ || !this->schema_) throw std::invalid_argument("Invalid Filter Argument");
    bool found = false;
    size_t index = 0;
    for(const auto& [name,type]: this->schema_->fields()){
      if(name == this->condition_.field){
        found = true;
        column_index = index;
        break;
      }
      index++;
    }
    if(!found) throw std::invalid_argument("Unknown filter column");
    auto field_type = this->schema_->type(this->condition_.field);
    if((field_type == Field_type::INT && !std::holds_alternative<int>(this->condition_.value))
        || (field_type == Field_type::VARCHAR && !std::holds_alternative<std::string>(this->condition_.value))){
      throw std::invalid_argument("Invalid Condition Column Type");
    }
}


void Filter::init(){
  child_->init();
}
bool Filter::next(std::shared_ptr<Row> row){
  while(child_->next(row)){
    if(evaluate(row)){
      return true;
    }
  }
  return false;
}
void Filter::close(){
  child_->close();
}


bool Filter::evaluate(std::shared_ptr<Row> row){
  if(!row){
    throw std::runtime_error("Filter received a null row");
  }
  if(column_index >= row->tuple.size()){
    throw std::out_of_range("Tuple column is out of range.");
  }
  const auto& lhs = row->tuple[column_index];
  const auto& rhs = condition_.value;
  if(lhs.index() != rhs.index()){
    throw std::invalid_argument("Condition and index types are different.");
  }
  if(std::holds_alternative<int>(lhs)){
    int l = std::get<int>(lhs);
    int r = std::get<int>(rhs);
    switch(condition_.op){
      case Operator::EQ : return l == r;
      case Operator::NE : return l != r;
      case Operator::LT : return l <  r;
      case Operator::GT : return l >  r;
      case Operator::LE : return l <= r;
      case Operator::GE : return l >= r;
    }
  }
  else{
    std::string l = std::get<std::string>(lhs);
    std::string r = std::get<std::string>(rhs);
    switch(condition_.op){
      case Operator::EQ : return l == r;
      case Operator::NE : return l != r;
      case Operator::LT : return l <  r;
      case Operator::GT : return l >  r;
      case Operator::LE : return l <= r;
      case Operator::GE : return l >= r;
    }
  }
  return false;
}




