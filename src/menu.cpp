#include "menu.hpp"
#include "draw.hpp"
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
