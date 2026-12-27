#include "menu.hpp"
#include "draw.hpp"
#include "list.hpp"
#include "state.hpp"
#include "todo.hpp"
#include "files.hpp"
#include <cmath>
#include <execution>
#include <linux/limits.h>
#include <print>
#include <algorithm>
#include <string>
#include <vector>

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

void typing_box::render(){
    int colour = enabled ? TB_YELLOW : TB_GREEN;
    size_t width = 0;

    for (const std::string &i : paragraph){
        if (i.size() > width){
            width = static_cast<int>(i.size());
        }
    }
    if (cursor_x == static_cast<int>(paragraph[cursor_y].size())){
        width += 1;
    }
    size_t half_width = round(width /2.0);

    size_t half_height = round(paragraph.size() /2.0);

    size_t start_y = y - half_height;
    size_t start_x = x - round(base_length /2.0);

    int end_x = width > base_length ? static_cast<int>(start_x + width) : static_cast<int>(start_x + base_length);
    draw::draw_paragraph(start_x, start_y + 1, paragraph);
    draw::draw_square(start_x - 1, start_y,  end_x, start_y + paragraph.size() + 1, colour, title);
    if (typing){
        tb_set_cursor(start_x + cursor_x, start_y + cursor_y + 1);
    }
    else{
        tb_hide_cursor();
    }
}

typing_box::typing_box(int X, int Y, bool is_enabled, bool is_typing, std::string new_title){
    x = X;
    y = Y;
    title = new_title;
    typing = is_typing;
    enabled = is_enabled;

    auto get_paragraph = [&](std::string str){
        std::vector<std::string> paragraph = {};
        paragraph.reserve(std::count(str.begin(), str.end(), '\n') + 1);
        size_t start = 0;
        size_t pos = str.find('\n');
        while (pos != std::string::npos) {
            paragraph.emplace_back(str.substr(start, pos - start));
            start = pos + 1;
            pos = str.find('\n', start);
        }
        paragraph.emplace_back(str.substr(start));
        if (paragraph.empty()){
            return std::vector<std::string>{""};
        }
        return paragraph;
    };
    paragraph = get_paragraph(text);
}

void typing_box::move_cursor(int change_x, int change_y){
    if (!typing){
        return;
    }
    cursor_x += change_x;
    cursor_y += change_y;
    std::println(files::log, "cursor x: {} , cursor y: {}", cursor_x, cursor_y);
    cursor_y = std::clamp(cursor_y, 0, static_cast<int>(paragraph.size() -1 ));
    cursor_x = std::clamp(cursor_x, 0, static_cast<int>(paragraph[cursor_y].size()));
}
void typing_box::insert_character(char c){
    if (!typing){
        return;
    }
    paragraph[cursor_y].insert(paragraph[cursor_y].begin() + cursor_x, c);
    move_cursor(1, 0);
}
void typing_box::newline(){
    if (!typing){
        return;
    }
    paragraph.insert(paragraph.begin() + cursor_y + 1, paragraph[cursor_y].substr(cursor_x));
    paragraph[cursor_y].erase(paragraph[cursor_y].begin() + cursor_x, paragraph[cursor_y].end());
    cursor_x = 0;
    move_cursor(0, 1);
}
void typing_box::backspace(){
    if (!typing){
        return;
    }
    if (cursor_x <= 0 and cursor_y <= 0){
        return;
    }
    else if (cursor_x <= 0){
        cursor_x = paragraph[cursor_y -1].size();
        paragraph[cursor_y - 1] += paragraph[cursor_y].substr(0);
        paragraph.erase(paragraph.begin() + cursor_y);
        move_cursor(0, -1);
        return;
    }
    paragraph[cursor_y].erase(paragraph[cursor_y].begin() + cursor_x - 1);
    move_cursor(-1, 0);
}
std::string& typing_box::get_string(){
    paragraph_to_text();
    return text;
}
void typing_box::paragraph_to_text(){
    text.clear();
    for (std::string i : paragraph){
        if (!text.empty()){
            text+= '\n';
        }
        text += i;
    }
}
void typing_box::toggle_typing(){
    typing = !typing;
}

void option_box::render(){
    int colour = enabled ? TB_YELLOW : TB_GREEN;

    int current_width = current_option.length();
    int current_half_width = round(current_option.length() /2.0);
    int current_start_x = x - round(base_length /2.0);
    int current_end_x;
    if (base_length > current_width){
        current_end_x = current_start_x + base_length;
    }
    else{
        current_end_x = current_start_x + current_width;
    }

    draw::draw_square(current_start_x - 1, y - 1, current_end_x, y + 1, colour, title);

    tb_print(current_start_x, y , TB_DEFAULT | TB_BOLD, TB_DEFAULT, current_option.c_str());
    if (choosing){
        size_t width = 0;

        for (const std::string &i : options){
            if (i.size() > width){
                width = static_cast<int>(i.size());
            }
        }

        size_t half_width = round(width /2.0);

        size_t half_height = round(options.size() /2.0);

        size_t start_y = y + 4 - half_height;
        size_t start_x = x - round(base_length / 2.0);

        int end_x = width > base_length ? static_cast<int>(start_x + width) : static_cast<int>(start_x + base_length);

        for (int i = 0; i < options.size(); i++){
            std::string copy =options[i];
            for (int j = copy.size(); j < end_x - start_x; j++){
                copy += " ";
            }
            if (focus == i){
                tb_print(start_x, start_y + 1 + i, TB_DEFAULT | TB_REVERSE, TB_DEFAULT , copy.c_str());
            } else{
                tb_print(start_x , start_y + 1 + i, TB_DEFAULT, TB_DEFAULT , copy.c_str());
            }

        }
        draw::draw_square(start_x - 1, start_y,  end_x, start_y + options.size() + 1);

    }
}

void option_box::toggle(){
    if (choosing == true){
        current_option = options[focus];
    }
    choosing = !choosing;
    if (choosing){
        last_y = y + 4 - round(options.size() /2.0) + options.size() + 1;
    }
    else {
        last_y = y + 1;
    }
}

option_box::option_box(int X, int Y, bool is_enabled,std::vector<std::string> opts, std::string new_title)
{
    x = X;
    y = Y;
    last_y = y + 1;
    title = new_title;
    options = opts;
    current_option = options[0];
    enabled = is_enabled;
}

void option_box::change_focus(int change){
    focus += change;
    focus = std::clamp(focus, 0, static_cast<int>(options.size() - 1));
}
const std::string& option_box::get_current_option() const {
    return current_option;
}

bool& option_box::get_open() {
    return choosing;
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

void todo_editor::render(){
    draw::draw_centered_bordered_text("EDIT", draw::middle_y() - 5, TB_DEFAULT | TB_DIM);
    urgency_box.render();
    name_box.render();
    confirm_button.set_position(draw::middle_x(), urgency_box.pos_plus_height() + 2);
    confirm_button.render();
}

void todo_editor::change_focus(int change){
    std::println(files::log, "focus changing : {}, focus is: {}",change, focus);
    focus += change;
    focus = std::clamp(focus, 0, 2);
    std::println(files::log, "focus becomes: {}", focus);
    switch(focus){
       case NAME_BOX:
           name_box.enabled = true;
           urgency_box.enabled = false;
           confirm_button.enabled = false;
           break;
       case URGENCY_BOX:
           name_box.enabled = false;
           urgency_box.enabled = true;
           confirm_button.enabled = false;
           break;
       case CONFIRM_BUTTON:
           name_box.enabled = false;
           urgency_box.enabled = false;
           confirm_button.enabled = true;
           break;
    }
}
void todo_editor::cycle_focus(int change){
    focus += change;
    focus = (3 - (focus % 3)) % 3;
    switch(focus){
       case NAME_BOX:
           name_box.enabled = true;
           urgency_box.enabled = false;
           confirm_button.enabled = false;
           break;
       case URGENCY_BOX:
           name_box.enabled = false;
           urgency_box.enabled = true;
           confirm_button.enabled = false;
           break;
       case CONFIRM_BUTTON:
           name_box.enabled = false;
           urgency_box.enabled = false;
           confirm_button.enabled = true;
           break;
    }
}

void todo_editor::handle_event(tb_event *ev){
    switch (focus) {
        case NAME_BOX:
            if (ev->ch == 'q' and name_box.is_typing() == false){
                state::current = state::MENU;
            }
            if (ev->ch == 'j' and name_box.is_typing() == false){
                change_focus(1);
            }
            if (ev->key == TB_KEY_ESC and name_box.is_typing() == false){
                state::current = state::MENU;
            }
            if (ev->key == TB_KEY_ESC and name_box.is_typing()){
                name_box.toggle_typing();
            }
            if (ev->ch == 'k' and name_box.is_typing() == false){
                change_focus(-1);
            }
            if (ev->key == TB_KEY_ENTER){
                name_box.toggle_typing();
                if (name_box.is_typing() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->key == TB_KEY_BACKSPACE or ev->key == TB_KEY_BACKSPACE2){
                name_box.backspace();
            }
            if (ev->key == TB_KEY_ARROW_LEFT){
                name_box.move_cursor(-1, 0);
            }
            if (ev->key == TB_KEY_ARROW_RIGHT){
                name_box.move_cursor(1, 0);
            }
            if (ev->ch != 0){
                name_box.insert_character(ev->ch);
            }
            break;
        case URGENCY_BOX:
            if (urgency_box.get_open() == false){
                std::println(files::log, "IT WASN'T OPEN!");
            }
            else {
                std::println(files::log, "IT WAS OPEN!");
            }
            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->ch == 'j'){
                if (urgency_box.get_open() == true){
                    urgency_box.change_focus(1);
                }
                else {
                    change_focus(1);
                }
            }
            if (ev->ch == 'k'){
                std::println(files::log, "I'M PRESSING K");
                if (urgency_box.get_open() == true){
                    urgency_box.change_focus(-1);
                }
                else{
                    std::println(files::log, "I'M TRYING");
                    change_focus(-1);
                }
            }
            if (ev->key == TB_KEY_ENTER){
                urgency_box.toggle();
                if (urgency_box.get_open() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_ESC and urgency_box.get_open() == true){
                urgency_box.toggle();
            }
            if (ev->key == TB_KEY_ESC and urgency_box.get_open() == false){
                state::current = state::MENU;
            }
            if (ev->ch == 'q' and name_box.is_typing() == false){
                state::current = state::MENU;
            }
            break;

        case CONFIRM_BUTTON:
            if (ev->ch == 'q'){
                state::current = state::MENU;
            }
            if (ev->ch == 'j' or ev->key == TB_KEY_ARROW_DOWN){
                change_focus(1);
            }
            if (ev->ch == 'k' or ev->key == TB_KEY_ARROW_UP){
                change_focus(-1);
            }
            if (ev->key == TB_KEY_ENTER){
                confirm_button.confirm();
            }
            break;
        default:
            focus = 0;
            break;
    }
}

void button::render(){
    auto colour = TB_GREEN;
    if (enabled){
        colour = TB_YELLOW;
    }
    int text_start_x = x - round(text.size() / 2.0) + 1;
    int text_end_x = text_start_x + text.size() -1;
    draw::draw_square(text_start_x - 1, y - 1, text_end_x + 1, y + 1, colour);
    tb_print(text_start_x, y, TB_DEFAULT | TB_BOLD, TB_DEFAULT, text.c_str());
}
void button::confirm(){
    command();
}

button::button(int X, int Y, std::string title, bool is_enabled){
    x = X;
    y = Y;
    text = title;
    enabled = is_enabled;
}

button::button(int X, int Y, std::string title, bool is_enabled, std::function<void()> function){
    x = X;
    y = Y;
    text = title;
    enabled = is_enabled;
    command = function;
}
void button::set_command(std::function<void()> function){
    command = function;
}
