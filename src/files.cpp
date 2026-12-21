#include "files.hpp"
#include "list.hpp"

void read_file(){
    std::ifstream file;
    file >> list::json_list;
}
void write_todo(){
std::ofstream file("todo.json");
file << list::json_list.dump();
file.close();
}
