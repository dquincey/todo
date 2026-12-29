#include "list.hpp"
#include "files.hpp"
#include "json.hpp"
#include "todo.hpp"
#include <algorithm>

using nlohmann::json;

namespace list {
    nlohmann::json json_list = nlohmann::json::array();
    std::vector<todo> todo_list;
    std::vector<period> period_list;
    void todos_into_json(){
        json_list.clear();
        for (todo t : todo_list){
            json j;
            j["urgency"] = t.urgency;
            j["name"] = t.name;
            j["type"] = t.type;
            // Add in the date
            json_list.emplace_back(j);
        }
    }
    void json_into_todos(){
        todo_list.clear();
        for (json j : json_list){
            todo t;
            t.urgency=j["urgency"];
            t.name=j["name"] ;
            t.type =j["type"] ;
            todo_list.emplace_back(t);
        }
    }
    void sort(){
        std::ranges::sort(todo_list, std::ranges::greater{}, &todo::urgency);
        files::write_todo();
    }
} // namespace list
