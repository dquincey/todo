#include "calendar.hpp"
#include "draw.hpp"
#include <chrono>
#include <print>
#include "time.hpp"
#include "files.hpp"


void calendar::render(){
    std::println(files::log, "now: {}", Time::to_string(std::chrono::system_clock::now()));
    draw::draw_centered_text(Time::to_string(std::chrono::system_clock::now()), 1, TB_DEFAULT | TB_DIM, TB_DEFAULT);
    std::array<std::string, 7> days =
        {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

    int day_distance = round(tb_width() / 7.0);

    for (int i = 0; i < 7; i++){
        int x1 = 1 + i*day_distance ;
        int x2 = i == 6 ? tb_width() - 1 :1 + i*day_distance + day_distance - 1;
        auto colour = TB_GREEN;
        if (Time::current_day() -1 == i){
            colour = TB_RED;
        }
        draw::draw_square(x1, draw::middle_y(), x2,
            tb_height() - 1, TB_GREEN, days[i], colour ,true);
    }
}
