#include "calendar.hpp"
#include "draw.hpp"
#include <chrono>
#include <print>
#include "time.hpp"
#include "files.hpp"
#include "todo.hpp"
#include "list.hpp"


void calendar::render(){
    draw::draw_centered_text(Time::to_string(std::chrono::system_clock::now()), 1, TB_DEFAULT | TB_DIM, TB_DEFAULT);
    std::array<std::string, 7> days =
        {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

    int day_distance = round(tb_width() / 7.0);

    std::array<int,7> middles;

    for (int i = 0; i < 7; i++){
        int x1 = 1 + i*day_distance ;
        int x2 = i == 6 ? tb_width() - 1 :1 + i*day_distance + day_distance - 1;
        middles[i] = round((x1 + x2) /2.0);
        auto colour = TB_GREEN;
        if (Time::current_day() == i){
            colour = TB_RED;
        }
        draw::draw_square(x1, draw::middle_y(), x2,
            tb_height() - 1, TB_GREEN, days[i], colour ,true);
    }

    for (int i = 0; i < list::period_list.size(); i++){
        int start = Time::day_from_date(list::period_list[i].start);
        int end = Time::day_from_date(list::period_list[i].end);
        draw::draw_line_with_text(
            middles[start],
            middles[end],
            draw::middle_y() - 2 - i * 2,
            list::period_list[i].colour,
            list::period_list[i].name, list::period_list[i].colour
        );
    }
}
