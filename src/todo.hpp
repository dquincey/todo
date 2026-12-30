#pragma once
#include "draw.hpp"
#include <chrono>
#include <optional>
#include <string>
#include <chrono>
enum class todo_types {
    TODO,
    ROUTINE,
    EVENT,
    DEADLINE
};
struct todo {
    int urgency;
    std::string name;
    todo_types type;
    std::optional<std::chrono::system_clock::time_point> start_time;
    std::optional<std::chrono::system_clock::time_point> end_time;
    bool inline is_overdue(){
        if (!start_time.has_value()) return false;

        auto now = std::chrono::system_clock::now();

        return now > start_time;
    }
};

struct period {
    std::string name;
    std::chrono::system_clock::time_point start;
    std::chrono::system_clock::time_point end;
    int colour = draw::random_color({TB_GREEN, TB_BLACK, TB_WHITE});
};
