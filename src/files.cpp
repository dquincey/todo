#include "files.hpp"
#include "list.hpp"

namespace files{
    void read_file(){
        std::ifstream file("todo.json");
        file >> list::json_list;
        list::json_into_todos();
    }

    void write_todo(){
        list::todos_into_json();
        std::ofstream file("todo.json");
        file << list::json_list.dump(4);
        file.close();
    }
}//namespace files
