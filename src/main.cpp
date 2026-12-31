#include "draw.hpp"
#include "state.hpp"
#include "todo.hpp"
#include <chrono>
#include <format>
#include <termios.h>
#define TB_IMPL
#include "termbox2.h"
#include "json.hpp"
#include "list.hpp"
#include "files.hpp"
#include <fstream>
#include <print>
#include "draw.hpp"
#include "menu.hpp"
#include "editor.hpp"
#include "calendar.hpp"

using nlohmann::json;

bool running = true;

int main(){
    files::create_file();

    period p1;
    p1.name = "school innit";
    p1.start = std::chrono::system_clock::now();
    p1.end = p1.start + std::chrono::days(5);
    list::period_list.emplace_back(p1);
    period p2;
    p2.name = "something else";
    p2.start = std::chrono::system_clock::now() - std::chrono::days(4);
    p2.end = p2.start + std::chrono::days(5);
    list::period_list.emplace_back(p2);

    tb_set_output_mode(TB_OUTPUT_NORMAL);

    tb_init();

    todo_menu todo_display;

    state::current = state::DAY;

    todo_editor editor;

    menu main = menu({"Create TODO", "List TODOs","Quit"}, true, draw::middle_x(), draw::middle_y(), 10, 3);

    main.set_commands({
        [&](){editor.start_editor();},
        [](){state::switch_state(state::TODO_LIST);},
        [](){running = false; },
    });

    calendar cal;

    tb_event ev;


    files::read_file();

    todo t1;
    t1.start_time = std::chrono::system_clock::now();
    t1.name = "Play videogames";
    list::todo_list.emplace_back(t1);
    todo t3;
    t3.start_time = std::chrono::system_clock::now() - std::chrono::hours(3);
    t3.name = "Do a thing";
    list::todo_list.emplace_back(t3);
    todo t2;
    t2.start_time = std::chrono::system_clock::now() - std::chrono::days(2);
    t2.name = "Don't go outside";
    list::todo_list.emplace_back(t2);

    while(running){
        tb_clear();
        switch (state::current) {
            case state::MENU:
                tb_hide_cursor();
                menu::current->render();
                break;
            case state::TODO_LIST:
                todo_display.render();
                break;
            case state::EDITOR:
                editor.render();
                break;
            case state::DAY:
                cal.render();
                cal.day_view.render();
                break;
            case state::CALENDAR:
                cal.render();
                break;
            default:
                break;
        }

        tb_present();

        tb_peek_event(&ev, 50);

        switch (state::current) {
            case state::MENU:
                if (ev.ch == 'j'){
                    menu::current->move_focus(1);
                }
                if (ev.ch == 'k'){
                    menu::current->move_focus(-1);
                }
                if (ev.key == TB_KEY_ENTER){
                    menu::current->confirm();
                }
                if (ev.ch == 'q'){
                    running = false;
                }
                break;
            case state::TODO_LIST:
                if (ev.ch == 'j'){
                    todo_display.change_focus(1);
                }
                if (ev.ch == 'k'){
                    todo_display.change_focus(-1);
                }
                if (ev.ch == 'q'){
                    state::switch_state(state::MENU);
                }
                if (ev.key == TB_KEY_BACKSPACE or ev.key == TB_KEY_BACKSPACE2){
                    todo_display.delete_todo();
                }
                if (ev.key == TB_KEY_ENTER){
                    editor.start_editor(todo_display.get_focus());
                }
                if (ev.key == TB_KEY_ESC){
                    state::switch_state(state::MENU);
                }
                break;
            case state::EDITOR:
                editor.handle_event(&ev);
                break;
            case state::CALENDAR:
                if (ev.ch == 'q'){
                    running = false;
                }
                if (ev.ch == 'h' or ev.key == TB_KEY_ARROW_LEFT){
                    cal.move_focus(-1);
                }
                if (ev.ch == 'l' or ev.key ==TB_KEY_ARROW_RIGHT ){
                    cal.move_focus(1);
                }
            default:
                if (ev.ch == 'q'){
                    running = false;
                }
                break;
        }
    }
    files::log.close();
    tb_shutdown();
}
