#include "time.hpp"
#include <bits/chrono.h>
#include <cmath>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
namespace Time {
    int current_day(){
        auto now = std::chrono::system_clock::now();
        auto local_now = std::chrono::zoned_time{std::chrono::current_zone(), now}.get_local_time();
        std::chrono::weekday local_wd{std::chrono::floor<std::chrono::days>(local_now)};

        return static_cast<int>(local_wd.iso_encoding()) - 1;
    }
    int day_from_date(std::chrono::system_clock::time_point tp){
        auto local_date = std::chrono::zoned_time{std::chrono::current_zone(), tp}.get_local_time();
        std::chrono::weekday local_wd{std::chrono::floor<std::chrono::days>(local_date)};

        return static_cast<int>(local_wd.iso_encoding()) - 1;
    }

    std::string to_string(const std::chrono::system_clock::time_point& tp){
        auto rounded = std::chrono::floor<std::chrono::seconds>(tp);
        return std::format("{:%d-%m-%Y %H:%M:%S}", rounded);
    }

    auto from_string(const std::string& str){
        std::chrono::sys_seconds tp;
        std::istringstream iss(str);

        iss >> std::chrono::parse("%d-%m-%YT%H:%M:%S", tp);

        if (iss.fail()){
            throw std::runtime_error("Invalid date/time");
        }

        return tp;
    }
}
