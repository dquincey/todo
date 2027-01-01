#include "editor.hpp"
#include <algorithm>
#include <optional>
#include <print>
#include <string>
#include "files.hpp"
#include "list.hpp"
#include "state.hpp"
#include "todo.hpp"

void todo_editor::render(){
    draw::draw_centered_bordered_text("EDIT", draw::middle_y() - 5, TB_DEFAULT | TB_DIM);
    urgency_box.render();
    name_box.render();
    confirm_button.set_position(draw::middle_x(), urgency_box.pos_plus_height() + 2);
    confirm_button.render();
    day_box.render();
    month_box.render();
    year_box.render();
}

void todo_editor::change_focus(int change){
    focus += change;
    focus = std::clamp(focus, 0, 5);
    enable_to_focus();
}
void todo_editor::cycle_focus(int change){
    focus += change;
    focus = (5 + (focus % 5)) % 5;
    enable_to_focus();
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
                if (urgency_box.get_open() == true){
                    urgency_box.change_focus(-1);
                }
                else{
                    change_focus(-1);
                }
            }
            if (ev->key == TB_KEY_ENTER){
                urgency_box.toggle();
                if (urgency_box.get_open() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_ESC and urgency_box.get_open() == false){
                state::current = state::MENU;
            }
            if (ev->key == TB_KEY_ESC and urgency_box.get_open() == true){
                urgency_box.get_open() = false;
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
            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->key == TB_KEY_ENTER){
                confirm_button.confirm();
            }
            if (ev->key == TB_KEY_ESC and urgency_box.get_open() == false){
                state::current = state::MENU;
            }
            break;
        case DAY_BOX:

            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->ch == 'j'){
                if (day_box.get_open() == true){
                    day_box.change_focus(1);
                }
                else {
                    change_focus(1);
                }
            }
            if (ev->ch == 'k'){
                if (day_box.get_open() == true){
                    day_box.change_focus(-1);
                }
                else{
                    change_focus(-1);
                }
            }
            if (ev->key == TB_KEY_ENTER){
                day_box.toggle();
                if (urgency_box.get_open() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_ESC and day_box.get_open() == false){
                state::current = state::MENU;
            }
            if (ev->key == TB_KEY_ESC and day_box.get_open() == true){
                day_box.get_open() = false;
            }
            break;
        case MONTH_BOX:
            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->ch == 'j'){
                if (month_box.get_open() == true){
                    month_box.change_focus(1);
                }
                else {
                    change_focus(1);
                }
            }
            if (ev->ch == 'k'){
                if (month_box.get_open() == true){
                    month_box.change_focus(-1);
                }
                else{
                    change_focus(-1);
                }
            }
            if (ev->key == TB_KEY_ENTER){
                month_box.toggle();
                if (month_box.get_open() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_ESC and month_box.get_open() == false){
                state::current = state::MENU;
            }
            if (ev->key == TB_KEY_ESC and month_box.get_open() == true){
                month_box.get_open() = false;
            }
            break;
        case YEAR_BOX:
            if (ev->ch == 'q' and year_box.is_typing() == false){
                state::current = state::MENU;
            }
            if (ev->ch == 'j' and year_box.is_typing() == false){
                change_focus(1);
            }
            if (ev->key == TB_KEY_ESC and year_box.is_typing() == false){
                state::current = state::MENU;
            }
            if (ev->key == TB_KEY_ESC and year_box.is_typing()){
                year_box.toggle_typing();
            }
            if (ev->ch == 'k' and year_box.is_typing() == false){
                change_focus(-1);
            }
            if (ev->key == TB_KEY_ENTER){
                year_box.toggle_typing();
                if (year_box.is_typing() == false){
                    change_focus(1);
                }
            }
            if (ev->key == TB_KEY_TAB){
                cycle_focus(1);
            }
            if (ev->key == TB_KEY_BACKSPACE or ev->key == TB_KEY_BACKSPACE2){
                year_box.backspace();
            }
            if (ev->key == TB_KEY_ARROW_LEFT){
                year_box.move_cursor(-1, 0);
            }
            if (ev->key == TB_KEY_ARROW_RIGHT){
                year_box.move_cursor(1, 0);
            }
            if (ev->ch != 0){
                year_box.insert_character(ev->ch);
            }
            break;
        default:
            focus = 0;
            break;
    }
}

void todo_editor::enable_to_focus(){
    switch(focus){
        case NAME_BOX:
            name_box.enabled = true;
            urgency_box.enabled = false;
            confirm_button.enabled = false;
            day_box.enabled = false;
            month_box.enabled = false;
            year_box.enabled = false;
            break;
        case URGENCY_BOX:
            name_box.enabled = false;
            urgency_box.enabled = true;
            confirm_button.enabled = false;
            day_box.enabled = false;
            month_box.enabled = false;
            year_box.enabled = false;
            break;
        case CONFIRM_BUTTON:
            name_box.enabled = false;
            urgency_box.enabled = false;
            confirm_button.enabled = true;
            day_box.enabled = false;
            month_box.enabled = false;
            year_box.enabled = false;
            break;
        case DAY_BOX:
            name_box.enabled = false;
            urgency_box.enabled = false;
            confirm_button.enabled = false;
            day_box.enabled = true;
            month_box.enabled = false;
            year_box.enabled = false;
            break;
        case MONTH_BOX:
            name_box.enabled = false;
            urgency_box.enabled = false;
            confirm_button.enabled = false;
            day_box.enabled = false;
            month_box.enabled = true;
            year_box.enabled = false;
            break;
        case YEAR_BOX:
            name_box.enabled = false;
            urgency_box.enabled = false;
            confirm_button.enabled = false;
            day_box.enabled = false;
            month_box.enabled = false;
            year_box.enabled = true;
            break;
    }
}
void todo_editor::start_editor(std::optional<int> todo_index){
    urgency_box.clear();
    name_box.clear();
    day_box.clear();
    month_box.clear();
    year_box.clear();
    focus = 0;
    enable_to_focus();
    if (todo_index.has_value()){
        todo& t = list::todo_list[todo_index.value()];
        current_mode = mode::EDITING;
        name_box.set_text(t.name);
        urgency_box.set_current_option(std::to_string(t.urgency));
        editing_index = todo_index.value();
    }
    else {
        current_mode = mode::CREATING;
    }
    state::switch_state(state::EDITOR);
}

void todo_editor::confirm(){
    todo t;
    t.urgency = std::stoi(urgency_box.get_current_option());
    t.name = name_box.get_string();
    t.type = todo_types::TODO;
    if (current_mode == mode::CREATING){
        list::todo_list.emplace_back(t);
    }
    else if (current_mode == mode::EDITING){
        list::todo_list[editing_index] = t;
    }
    files::write_todos();
}
