#pragma once

#include <vector>
#include <string>
#include "buffer.hpp"

void print_table(
    const std::vector<std::string>& columns,
    const std::vector<Tuple>& rows
);
