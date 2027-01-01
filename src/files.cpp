#include "files.hpp"
#include "list.hpp"
#include <filesystem>
#include <fstream>
#include <print>

namespace files{
    void read_todos(){
        std::ifstream file("todo.json");
        file >> list::json_list_todo;
        list::json_into_todos();
    }
    void create_files(){
        std::filesystem::path todo_path = "todo.json";
        if (!std::filesystem::exists(todo_path) or std::filesystem::file_size(todo_path) == 0){
            std::ofstream file(todo_path);
            file << "[]";
        }
        std::filesystem::path period_path= "todo.json";
        if (!std::filesystem::exists(period_path) or std::filesystem::file_size(period_path) == 0){
            std::ofstream file(period_path);
            file << "[]";
        }
    }

    void write_todos(){
        list::todos_into_json();
        std::ofstream file("todo.json");
        file << list::json_list_todo.dump(4);
        file.close();
    }

    void write_periods(){
        list::periods_into_json();
        std::ofstream file("period.json");
        file << list::json_list_period.dump(4);
        file.close();
    }

    void read_periods(){
        std::ifstream file("period.json");
        file >> list::json_list_period;
        list::json_into_periods();
    }
}//namespace files
