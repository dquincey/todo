#include "list.hpp"
#include "files.hpp"
#include "json.hpp"
#include "time.hpp"
#include "todo.hpp"
#include <algorithm>

using nlohmann::json;

namespace list {
    nlohmann::json json_list_todo = nlohmann::json::array();
    nlohmann::json json_list_period = nlohmann::json::array();
    std::vector<todo> todo_list;
    std::vector<period> period_list;
    void periods_into_json(){
        json_list_period.clear();
        for (period p: period_list){
            json j;
            j["name"] = p.name;
            j["start"] = Time::to_string(p.start);
            j["end"] = Time::to_string(p.end);
            json_list_period.emplace_back(j);
        }
    }
    void json_into_periods(){
        period_list.clear();
        for (json j: json_list_period){
            period p;
            p.name = j["name"];
            p.start = Time::from_string(j["start"]);
            p.end = Time::from_string(j["end"]);
            period_list.emplace_back(p);
        }
    }
    void todos_into_json(){
        json_list_todo.clear();
        for (todo t : todo_list){
            json j;
            j["urgency"] = t.urgency;
            j["name"] = t.name;
            if (t.start_time.has_value()){
                j["start_time"] = Time::to_string(t.start_time.value());
            }

            json_list_todo.emplace_back(j);
        }
    }
    void json_into_todos(){
        todo_list.clear();
        for (json j : json_list_todo){
            todo t;
            t.urgency=j["urgency"];
            t.name=j["name"];
            if (j.contains("start_time")){
                t.start_time = Time::from_string(j["start_time"]);
            }
            todo_list.emplace_back(t);
        }
    }
    void sort(){
        std::ranges::sort(todo_list, std::ranges::greater{}, &todo::urgency);
        files::write_todos();
    }
} // namespace list
