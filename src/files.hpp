#pragma once
#include <fstream>
#include <filesystem>

namespace files {
    inline std::ofstream log("debug.log");
    void read_file();
    void write_todo();

}
