#include "calendar.hpp"
#include "draw.hpp"
#include <algorithm>
#include <chrono>
#include <print>
#include "time.hpp"
#include "files.hpp"
#include "todo.hpp"
#include "list.hpp"
#include "algorithm"


void calendar::render(){
    draw::draw_centered_text(Time::to_string(std::chrono::system_clock::now()), 1, TB_DEFAULT | TB_DIM, TB_DEFAULT);
    std::array<std::string, 7> days =
        {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

    int day_distance = round(tb_width() / 7.0);

    std::array<int,7> middles;


    //Put the todos into the weeks
    std::array<std::vector<todo*>, 7> week_todos;
    for (size_t i = 0; i < list::todo_list.size(); i++){
        if (list::todo_list[i].start_time.has_value()){
            int day = Time::day_from_date(list::todo_list[i].start_time.value());
            week_todos[day].emplace_back(&list::todo_list[i]);
        }
        else if (list::todo_list[i].start_time.has_value()){
            int day = Time::day_from_date(list::todo_list[i].start_time.value());
            week_todos[day].emplace_back(&list::todo_list[i]);
        }
    }
    // Sort the todos in time
    for (size_t i = 0; i < week_todos.size(); i++){
        std::sort(week_todos[i].begin(), week_todos[i].end(),
            [&](todo* a, todo* b){
                return (a->start_time < b->start_time);
            });
    }


    // Render the days
    for (int i = 0; i < 7; i++){
        int x1 = 1 + i*day_distance;

        int x2 = i == 6 ? tb_width() - 1 :1 + i*day_distance + day_distance - 1;

        middles[i] = round((x1 + x2) /2.0);

        auto colour = TB_GREEN | TB_BOLD ;

        //Decide the the colour for today
        if (Time::current_day() == i){
            colour = TB_RED | TB_BOLD;
        }

        // Render the day
        draw::draw_square(x1, draw::middle_y(), x2,
            tb_height() - 1, TB_GREEN, days[i], colour ,true);

        // Render the todos
        for (size_t j = 0; j < week_todos[i].size(); j++){
            int top = draw::middle_y() + 1+ j;
            // int bottom = draw::middle_y() + 1+ j * 6 +6;
            const int offset = 2;
            std::string start_time = Time::to_string_time(week_todos[i][j]->start_time.value());
            if (week_todos[i][j]->start_time.has_value()){

            tb_set_cell(x1 + 1, top, 0x25CF, TB_DEFAULT, TB_DEFAULT);
            tb_print(
                x1 + offset + 1,
                top,
                TB_DEFAULT,
                TB_DEFAULT,
                std::format("{} {}", start_time, week_todos[i][j]->name).c_str()
            );
            }
        }
    }

    for (int i = 0; i < list::period_list.size(); i++){
        period& p =list::period_list[i];
        int weekday_start = Time::day_from_date(p.start);
        int weekday_end = Time::day_from_date(p.end);

        int start_pos = middles[weekday_start];
        int end_pos = middles[weekday_end];
        if (!Time::is_in_current_week(p.start)){
            start_pos = -1;
        }
        if (!Time::is_in_current_week(p.end)){
            end_pos = tb_width();
        }
        draw::draw_line_with_text(
            start_pos,
            end_pos,
            draw::middle_y() - 2 - i * 2,
            p.colour,
            p.name, p.colour
        );
    }
}
