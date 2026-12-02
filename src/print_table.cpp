#include "print_table.hpp"

void print_table(
  const std::vector<std::string>& columns,
  const std::vector<Tuple>& rows
) {
    std::vector<size_t> widths(columns.size());
    for (size_t i = 0; i < columns.size(); i++) {
      widths[i] = columns[i].size();
    }

    for (const auto& row : rows) {
      for (size_t i = 0; i < row.size(); i++) {
        size_t len = std::holds_alternative<int>(row[i])
          ? std::to_string(std::get<int>(row[i])).size()
          : std::get<std::string>(row[i]).size();

        widths[i] = std::max(widths[i], len);
      }
    }
    auto separator = [&]() {
      std::cout << "+";
      for (size_t width : widths) {
          std::cout << std::string(width + 2, '-') << "+";
      }
      std::cout << '\n';
    };
    separator();
    std::cout << "|";
    for (size_t i = 0; i < columns.size(); i++) {
        std::cout << " " << std::left
                  << std::setw(widths[i]) << columns[i] << " |";
    }
    std::cout << '\n';
    separator();
    for (const auto& row : rows) {
      std::cout << "|";
      for (size_t i = 0; i < row.size(); i++) {
        std::string value = std::holds_alternative<int>(row[i])
            ? std::to_string(std::get<int>(row[i]))
            : std::get<std::string>(row[i]);
        std::cout << " " << std::left
                  << std::setw(widths[i]) << value << " |";
      }
      std::cout << '\n';
    }
    separator();
}
