#include "time.hpp"
#include <bits/chrono.h>
#include <chrono>
#include <cmath>
namespace Time {
    int current_day(){
        auto now = std::chrono::system_clock::now();
        auto local_now = std::chrono::zoned_time{std::chrono::current_zone(), now}.get_local_time();
        std::chrono::weekday local_wd{std::chrono::floor<std::chrono::days>(local_now)};

        return static_cast<int>(local_wd.iso_encoding());
    }
}
