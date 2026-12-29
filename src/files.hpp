#pragma once
#include <fstream>

namespace files {
    inline std::ofstream log("debug.log");
    void read_file();
    void write_todo();
    void create_file();
}
