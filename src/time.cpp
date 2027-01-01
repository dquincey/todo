#include "time.hpp"
#include <bits/chrono.h>
#include <cmath>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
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
    const std::chrono::year_month_day get_current_ymd(){
        using namespace std::chrono;

        const zoned_time local_now{current_zone(), system_clock::now()};
        const auto local_today = floor<days>(local_now.get_local_time());
        const year_month_day ymd{local_today};
        return ymd;
    }
    const std::vector<std::string> get_days_for_month(int month, int year){
        std::chrono::year_month_day_last ymdl {std::chrono::year(year)/ std::chrono::month(month)/std::chrono::last};
        int day_num = static_cast<unsigned>(ymdl.day());
        std::vector<std::string> return_vector;
        for (int i = 1; i <= day_num; i++){
            return_vector.emplace_back(std::to_string(i));
        }
        return return_vector;
    }
    const std::vector<std::string> get_months(){
        std::vector<std::string> return_vector;
        for (int i = 1; i <= 12; i++){
            return_vector.emplace_back(std::to_string(i));
        }
        return return_vector;
    }
    const int monday_date(){
        using namespace std::chrono;

        zoned_time zt{current_zone(), system_clock::now()};
        local_days today = floor<days>(zt.get_local_time());

        local_days this_monday = today - (weekday{today} - Monday);

        year_month_day ymd{this_monday};
        return static_cast<int>(static_cast<unsigned>(ymd.day()));
    }
    const int get_weekday_date(int day){
        using namespace std::chrono;

        zoned_time zt{current_zone(), system_clock::now()};
        local_days today = floor<days>(zt.get_local_time());
        local_days monday = today - (weekday{today} - Monday);

        std::array<int, 7> week;

        for (int i = 0; i < 7; ++i) {
            local_days current = monday + days{i};
            year_month_day ymd{current};

            int day_int = static_cast<int>(static_cast<unsigned>(ymd.day()));

            week[i] = day_int;
        }

        return week[day];

    }
}
