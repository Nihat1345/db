#include "filter.hpp"
#include <typeinfo>

Filter::Filter(
    std::unique_ptr<Abstract_Operator> child,
    std::shared_ptr<Schema> schema,
    std::unique_ptr<Expression> condition
    ): child_(std::move(child)),schema_(std::move(schema)),condition_(std::move(condition)),column_index(0){
    if(!this->child_ || !this->schema_) throw std::invalid_argument("Invalid Filter Argument");
}


void Filter::init(){
  child_->init();
}
bool Filter::next(std::shared_ptr<Row>& row){
  while(child_->next(row)){
    if(evaluate(condition_.get(),*row)){
      return true;
    }
  }
  return false;
}
void Filter::close(){
  child_->close();
}


bool Filter::evaluate(const Expression* expr, Row& row){
  if(auto comparison = dynamic_cast<const Comparison_Expression*>(expr)){
    bool found = false;
    int index = 0;
    for(const auto& [name,type]: schema_->fields()){
      if(name == comparison->column){
        found = true;
        column_index = index;
        break;
      }
      index++;
    }
    if(!found) throw std::invalid_argument("Unknown filter column");
    if(column_index >= (int)row.tuple.size()){
      throw std::out_of_range("Tuple column is out of range.");
    }
    const auto& lhs = row.tuple[column_index];
    const auto& rhs = comparison->value;
    if(lhs.index() != rhs.index()){
      std::cout<<lhs.index()<<'\n';
      std::cout<<rhs.index()<<'\n';
      throw std::invalid_argument("Condition and index types are different.");
    }
    if(std::holds_alternative<int>(lhs)){
      int l = std::get<int>(lhs);
      int r = std::get<int>(rhs);
      switch(comparison->op){
        case Comparator::EQ : return l == r;
        case Comparator::NE : return l != r;
        case Comparator::LT : return l <  r;
        case Comparator::GT : return l >  r;
        case Comparator::LE : return l <= r;
        case Comparator::GE : return l >= r;
      }
    }
    else{
      std::string l = std::get<std::string>(lhs);
      std::string r = std::get<std::string>(rhs);
      switch(comparison->op){
        case Comparator::EQ : return l == r;
        case Comparator::NE : return l != r;
        case Comparator::LT : return l <  r;
        case Comparator::GT : return l >  r;
        case Comparator::LE : return l <= r;
        case Comparator::GE : return l >= r;
      }
    }
  }
  else if(auto binary = dynamic_cast<const Binary_Expression*>(expr)){
    if(binary->op == Logical_Operator::AND){
      return evaluate(binary->left.get(),row) && evaluate(binary->right.get(),row);
    }
    else if(binary->op == Logical_Operator::OR){
      return evaluate(binary->left.get(),row) || evaluate(binary->right.get(),row);
    }
  }
  else throw std::runtime_error("Invalid expression type");
  return false;
}




