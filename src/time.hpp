#pragma once
#include <chrono>
#include <ctime>
#include "todo.hpp"

namespace Time {
    int current_day();
    std::string to_string(const std::chrono::system_clock::time_point& tp);
    std::chrono::system_clock::time_point from_string(const std::string& str);
    int day_from_date(std::chrono::system_clock::time_point tp);
    bool is_in_current_week(std::chrono::system_clock::time_point tp);
    std::string to_string_time(const std::chrono::system_clock::time_point& tp);
    float time_to_float(std::chrono::system_clock::time_point tp);
}
