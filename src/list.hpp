#pragma once
#include "json.hpp"
#include <vector>
#include "todo.hpp"

namespace list{
    extern nlohmann::json json_list;
    extern std::vector<todo> todo_list;

} // namespace list
