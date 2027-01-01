#include "calendar.hpp"
#include "draw.hpp"
#include <algorithm>
#include <chrono>
#include <format>
#include <print>
#include "time.hpp"
#include "files.hpp"
#include "todo.hpp"
#include "list.hpp"
#include "algorithm"


void calendar::render(){
    draw::draw_centered_text(Time::to_string(std::chrono::system_clock::now()), 1, TB_DEFAULT | TB_DIM, TB_DEFAULT);

    std::array<std::string, 7> days =
        {
            "Mon",
            "Tue",
            "Wed",
            "Thu",
            "Fri",
            "Sat",
            "Sun"
        };

    for (int i = 0; i < 7; i++){
        days[i] += std::format(" {}", Time::get_weekday_date(i));
    }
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
        int box_colour = i == focus ? TB_GREEN:TB_GREEN;
        draw::draw_square(x1, draw::middle_y(), x2,
            tb_height() - 1, box_colour, days[i], colour ,true, true);

        // Render the todos
        int base = draw::middle_y() + 1;
        int todo_counter = 0;
        if (!week_todos[i].empty()){
            float last_time = Time::time_to_float(week_todos[i].back()->start_time.value());
            float first_time = Time::time_to_float(week_todos[i].front()->start_time.value());
            for (size_t j = 0; j +floor(first_time) <= last_time; j+=1){
                //Also print the nice times
                float current_todo_time = Time::time_to_float(week_todos[i][todo_counter]->start_time.value());
                float current_time = j + floor(first_time);

                int current_y = base + j;

                if (current_time/10 >= 1){
                    tb_print(x1+2, current_y, TB_DEFAULT | TB_DIM |TB_ITALIC, TB_DEFAULT, std::format("―― {}:00 ――",current_time).c_str());
                }
                else{
                    tb_print(x1+2, current_y, TB_DEFAULT | TB_DIM |TB_ITALIC, TB_DEFAULT, std::format("―― 0{}:00 ――",current_time).c_str());
                }

                std::string current_formatted_time = Time::to_string_time(week_todos[i][todo_counter]->start_time.value());
                // Actually render the todos
               if (current_todo_time >= current_time and current_todo_time < current_time + 1) {
                   tb_print(
                       x1 + 1,
                       current_y+1,
                       TB_DEFAULT,
                       TB_DEFAULT,
                       std::format("● {} {}", current_formatted_time, week_todos[i][todo_counter]->name).c_str()
                   );
                   base++;
                   todo_counter++;
               }
            }
        }
    }

    // Do time periods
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

void calendar::move_focus(int change){
    focus += change;
    focus = std::clamp(focus, 0, 6);
}

void day_editor::render(){
    draw::draw_square(tb_width() * 1 / 3, tb_height() * 1/8,tb_width() * 2/3 , tb_height() * 7/8,
        TB_GREEN,
        "Day view",
        TB_DEFAULT | TB_BOLD,
        true,
        true
    );
}
