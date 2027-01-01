#pragma once
#include "json.hpp"
#include <vector>
#include "todo.hpp"

namespace list{
    extern nlohmann::json json_list_todo;
    extern std::vector<todo> todo_list;
    extern std::vector<period> period_list;
    extern nlohmann::json json_list_period;
    void todos_into_json();
    void json_into_todos();
    void periods_into_json();
    void json_into_periods();
    void sort();
} // namespace list
