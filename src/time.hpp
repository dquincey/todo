#pragma once
#include <chrono>
#include <ctime>
#include "todo.hpp"

namespace Time {
    int current_day();
    std::string to_string(const std::chrono::system_clock::time_point& tp);
    std::chrono::system_clock::time_point from_string(const std::string& str);
    bool is_in_current_week(std::chrono::system_clock::time_point tp);
    int day_from_date(std::chrono::system_clock::time_point tp);
    std::string to_string_time(const std::chrono::system_clock::time_point& tp);
    float time_to_float(std::chrono::system_clock::time_point tp);
    const std::chrono::year_month_day get_current_ymd();
    const std::vector<std::string> get_months();
    const std::vector<std::string> get_days_for_month(int month, int year = static_cast<int>(get_current_ymd().year()));
    const int monday_date();
    const int get_weekday_date(int day);
}
