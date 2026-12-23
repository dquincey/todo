#include "menu.hpp"
#include "draw.hpp"
#include "list.hpp"
#include "todo.hpp"
#include "files.hpp"
#include <print>
#include <algorithm>

void menu::switch_to(menu *m) {
    current = m;
}

void menu::move_focus(int change){
    focus += change;
    focus = std::clamp(focus, 0, static_cast<int>(options.size() -1));
}

void menu::confirm(){
    commands[focus]();
}

void menu::render(){
    draw::draw_square(x1, y1, x2, y2);

    int midpoint_y = static_cast<int>((y1 + y2)/2.0);
    int start_y = static_cast<int>(midpoint_y - options.size() / 2);
    for (int i = 0; i < static_cast<int>( options.size() ); i ++){

        auto colour = i == focus ? TB_RED | TB_BOLD : TB_DEFAULT | TB_DIM;

        int half_of_string = static_cast<int>(options[i].length() / 2);
        if (focus == i){
            tb_set_cell(x1 + padding_x - 2, start_y + i, '>', TB_BOLD, TB_DEFAULT);
        }
        tb_print(x1 + padding_x, start_y + i, TB_DEFAULT | colour, TB_DEFAULT, options[i].c_str());
    }
}
void menu::set_commands(std::vector<std::function<void()>> c){
    commands = c;
}

menu::menu(std::vector<std::string> new_opts, bool enable, int X, int Y, int pad_x, int pad_y)
    : options(new_opts)
    , padding_x(pad_x)
    , padding_y(pad_y)

{
    focus = 0;
    int longest = 0;
    for (std::string i : options) {
        if (i.size() > longest) {
            longest = i.size();
        }
    }

    x1 = X - std::round(longest / 2 + padding_x);
    x2 = X + std::round(longest / 2 + padding_x);
    y1 = Y - std::round(options.size() / 2 + padding_y);
    y2 = Y + std::round(options.size() / 2 + padding_y);

    if (enable) {
        current = this;
    }
}

void todo_menu::render(){



    constexpr int base_length = 40;
    const int start_y = static_cast<int>(draw::middle_y() - list::todo_list.size() * 3 / 2 );

    draw::draw_centered_bordered_text(" TODO: ", start_y - 2, TB_DIM);

    auto draw_todo = [&](int y,todo t, auto colour = TB_GREEN){
        int x1 = static_cast<int>(draw::middle_x() - round(base_length /2.0));
        draw::draw_square(x1 , y, x1 + base_length, y+2, colour);
        tb_print(x1 + 1, y + 1, TB_DEFAULT, TB_DEFAULT, t.name.c_str());
    };

    if (list::todo_list.empty()){
        draw::draw_centered_text("None!", draw::middle_y());
    }
    for (int i = 0; i < list::todo_list.size(); i++){
        draw_todo(start_y + i * 3,list::todo_list[i], focus == i ? TB_YELLOW : TB_GREEN);
    }
}

void todo_menu::change_focus(int change){
    focus += change;
    focus = std::clamp(focus, 0, static_cast<int>(list::todo_list.size() - 1));
}
