#pragma once
#include "json.hpp"
#include <vector>
#include "todo.hpp"

namespace list{
    extern nlohmann::json json_list;
    extern std::vector<todo> todo_list;
    extern std::vector<period> period_list;
    void todos_into_json();
    void json_into_todos();
    void sort();
} // namespace list
