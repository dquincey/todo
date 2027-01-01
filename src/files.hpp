#pragma once
#include <fstream>

namespace files {
    inline std::ofstream log("debug.log");
    void read_todos();
    void write_todos();
    void create_files();
    void read_periods();
    void write_periods();
}
