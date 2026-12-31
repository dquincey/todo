#include "draw.hpp"
#include "files.hpp"
#include "termbox2.h"
#include <array>
#include <cmath>
#include <optional>
#include <print>
#include <random>
#include <string>
#include <variant>
#include "list.hpp"
#include "time.hpp"
#include "todo.hpp"
namespace draw {
void draw_square(int x1, int y1, int x2, int y2, int colour,
    std::optional<std::string> title, int title_colour, bool centered, bool fill){

    if (fill == true){
        for (int i = x1; i <= x2; i++){
            for (int j = y1; j <= y2; j++){
                tb_set_cell(i, j,' ', TB_DEFAULT, TB_DEFAULT);
            }
        }
    }
    for (int i = 0; i < x2 - x1; i++) {
        tb_set_cell(i + x1, y1, 0x2500, colour | TB_BOLD, TB_DEFAULT);
        tb_set_cell(i + x1, y2, 0x2500, colour | TB_BOLD, TB_DEFAULT);
    }
    for (int i = 0; i < y2 - y1; i++) {
        tb_set_cell(x1, i + y1, 0x2502, colour | TB_BOLD, TB_DEFAULT);
        tb_set_cell(x2, i + y1, 0x2502, colour | TB_BOLD, TB_DEFAULT);
    }
    tb_set_cell(x1, y1, 0x256D, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x2, y1, 0x256E, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x1, y2, 0x2570, colour | TB_BOLD, TB_DEFAULT);
    tb_set_cell(x2, y2, 0x256f, colour | TB_BOLD, TB_DEFAULT);
    if (title.has_value()) {
        if (centered == true){
            int center = round((x1 + x2) / 2.0);
            int half_title = round(title.value().length() / 2.0);
            tb_print(center - half_title, y1, title_colour, TB_DEFAULT, title.value().c_str());
        }
        else{
            tb_print(x1 + 2, y1, title_colour, TB_DEFAULT, title.value().c_str());
        }
    }
}

void draw_todos(){
    constexpr int base_length = 40;

    auto draw_todo = [&](int y,todo t){
        int x1 = static_cast<int>(middle_x() - round(base_length /2.0));
        draw_square(x1 , y, x1 + base_length, y+2);
        tb_print(x1 + 1, y + 1, TB_DEFAULT, TB_DEFAULT, t.name.c_str());
    };

    for (int i = 0; i < list::todo_list.size(); i++){
        draw_todo(static_cast<int>(middle_y() - list::todo_list.size()) + i * 3,list::todo_list[i]);
    }
}
void draw_centered_text(std::string text, int y, int fg , int bg){
    int text_start  = draw::middle_x() - static_cast<int>(text.size()/2);
    tb_print(text_start,y,fg, bg, text.c_str());
}
void draw_centered_bordered_text(std::string text, int y,  int square_colour ,int fg , int bg ){
    int text_start  = draw::middle_x() - static_cast<int>(text.size()/2);
    draw::draw_square(text_start -1 , y - 1, text_start + text.size(), y + 1, square_colour);
    tb_print(text_start,y,fg, bg, text.c_str());
}
void draw_paragraph(int x, int y,std::vector<std::string> paragraph){
    for (int i = 0; i < paragraph.size(); i++){
        tb_print(x, y + i, TB_DEFAULT, TB_DEFAULT, paragraph[i].c_str());
    }
}
void draw_week(){
    std::array<std::string, 7> days = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    int longest = 0;
    int start_y = middle_y() - 4;
    for (int i = 0; i < 7 ; i++){
        int length = static_cast<int>(days[i].size());
        std::println(files::log, "longest = {}, length = {}", longest, length);
        if (longest < length){
            longest = length;
        }
    }
    int half_longest = round(longest/2.0);
    for (int i = 0; i < 7 ; i++){
        auto colour = TB_DEFAULT;
        if (Time::current_day() -1 == i){
            colour = TB_RED;
        }
        tb_print(middle_x() - half_longest, start_y + i, colour | TB_BOLD, TB_DEFAULT, days[i].c_str());
    }
    draw_square(middle_x() - half_longest - 1, middle_y() - 5, middle_x() + half_longest + 1, middle_y() + 3,TB_GREEN );
}
void draw_line_with_text(int x1, int x2, int y, int colour, std::string text, int text_colour){

    tb_set_cell(x1, y, 0x25CF, colour, TB_DEFAULT);
    tb_set_cell(x2, y, 0x25CF, colour, TB_DEFAULT);
    for (int i = x1 + 1;i < x2; i++){
        tb_set_cell(i, y, 0x2501, colour , TB_DEFAULT);
    }
    int center = round((x1 + x2) / 2.0);
    int half_title = round(text.length() / 2.0);
    tb_print(center - half_title, y, text_colour | TB_BOLD, TB_DEFAULT, std::format(" {} ", text).c_str());

}
void draw_vertical_line_with_text(int top, int bottom, int x, int colour, std::string text, int text_colour, int offset){
    for (int i = top + 1;i < bottom; i++){
        tb_set_cell(x, i, 0x2503, colour , TB_DEFAULT);
    }

    tb_set_cell(x, top, 0x25CF, colour, TB_DEFAULT);
    tb_set_cell(x, bottom, 0x25CF, colour, TB_DEFAULT);
    int center = round((top + bottom) / 2.0);
    int half_title = round(text.length() / 2.0);
    tb_print(x + offset,center, text_colour | TB_BOLD, TB_DEFAULT, text.c_str());
}
uintattr_t random_color(const std::vector<uintattr_t>& exclude) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(1,8);
    static uintattr_t last = 0;
    uintattr_t colour;

    do {
        colour = dist(gen);
    } while (colour == last or std::find(exclude.begin(), exclude.end(), colour) != exclude.end());



    last = colour;
    return colour;
}
} // namespace draw
