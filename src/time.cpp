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

    bool is_in_current_week(std::chrono::system_clock::time_point tp) {
        using namespace std::chrono;

        const auto* tz = current_zone();
        auto local_now = zoned_time{tz, system_clock::now()}.get_local_time();
        auto local_tp  = zoned_time{tz, tp}.get_local_time();

        auto day_now = floor<days>(local_now);
        auto day_tp  = floor<days>(local_tp);

        auto monday_now = day_now - (weekday{day_now} - Monday);
        auto monday_tp  = day_tp  - (weekday{day_tp} - Monday);

        return monday_now == monday_tp;
    }

    std::string to_string(const std::chrono::system_clock::time_point& tp){
        auto rounded = std::chrono::floor<std::chrono::seconds>(tp);
        std::chrono::zoned_time local{std::chrono::current_zone(), rounded};
        return std::format("{:%d-%m-%Y %H:%M:%S}", local);
    }

    std::string to_string_time(const std::chrono::system_clock::time_point& tp){
        auto rounded = std::chrono::floor<std::chrono::minutes>(tp);
        std::chrono::zoned_time local{std::chrono::current_zone(), rounded};
        return std::format("{:%H:%M}", local);
    }

    std::chrono::system_clock::time_point from_string(const std::string& str){
        std::chrono::sys_seconds tp;
        std::istringstream iss(str);

        iss >> std::chrono::parse("%d-%m-%Y %H:%M:%S", tp);

        if (iss.fail()){
            throw std::runtime_error("Invalid date/time");
        }

        return tp;
    }
    float time_to_float(std::chrono::system_clock::time_point tp){
        std::chrono::zoned_time local_tz{std::chrono::current_zone(), tp};
        auto local_tp = local_tz.get_local_time();
        auto local_midnight = std::chrono::floor<std::chrono::days>(local_tp);
        std::chrono::duration<double, std::ratio<3600>> hours_since_midnight = local_tp - local_midnight;
        return hours_since_midnight.count();
    }
}
