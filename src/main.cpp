#include "draw.hpp"
#include "state.hpp"
#include "todo.hpp"
#include <format>
#define TB_IMPL
#include "termbox2.h"
#include "json.hpp"
#include "list.hpp"
#include "files.hpp"
#include <fstream>
#include <print>
#include "draw.hpp"
#include "menu.hpp"

using nlohmann::json;

bool running = true;

int main(){
    tb_init();

    todo_menu todo_display;

    state::current = state::TYPING;

    menu main = menu({"Create TODO", "List TODOs","Quit"}, true, draw::middle_x(), draw::middle_y(), 10, 3);

    main.set_commands({
        [](){running = false; },
        [](){state::switch_state(state::TODO_LIST);},
        [](){running = false; },
    });

    tb_event ev;

    typing_box typer = typing_box(draw::middle_x(), draw::middle_y(), true, true, "Title");

    files::read_file();

    option_box opts = option_box(draw::middle_x(), draw::middle_y(), true, {"1", "2", "3"}, "Priority");

    while(running){
        tb_clear();


        switch (state::current) {
            case state::MENU:
                menu::current->render();
                break;
            case state::TODO_LIST:
                todo_display.render();
                break;
            case state::TYPING:
                std::println(files::log, "RENDERING");
                typing_box::current->render();
                break;
            case state::OPTIONS:
                option_box::current->render();
        }

        tb_present();

        tb_poll_event(&ev);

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
            case state::TYPING:
                if (ev.key == TB_KEY_ARROW_LEFT){
                    typing_box::current->move_cursor(-1, 0);
                }
                if (ev.key == TB_KEY_ARROW_RIGHT){
                    typing_box::current->move_cursor(1, 0);
                }
                if (ev.key == TB_KEY_ARROW_UP){
                    typing_box::current->move_cursor(0, -1);
                }
                if (ev.key == TB_KEY_ARROW_DOWN){
                    typing_box::current->move_cursor(0, 1);
                }
                if (ev.key == TB_KEY_BACKSPACE or ev.key == TB_KEY_BACKSPACE2){
                    typing_box::current->backspace();
                }
                if (ev.key == TB_KEY_ENTER && (ev.mod & TB_MOD_ALT)){
                    typing_box::current->newline();
                }
                if (ev.key == TB_KEY_ENTER){
                    typing_box::current->toggle_typing();
                }
                if (ev.ch == 'q' and typing_box::current->is_typing() == false){
                    running = false;
                }
                else if (ev.ch != 0){
                    typing_box::current->insert_character(ev.ch);
                }
                break;
            case state::OPTIONS:
                if (ev.ch == 'q'){
                    running = false;
                }
                if (ev.key == TB_KEY_ENTER){
                    option_box::current->toggle();
                }
                if (ev.ch == 'j' or ev.key == TB_KEY_ARROW_DOWN){
                    option_box::current->change_focus(1);
                }
                if (ev.ch == 'k' or ev.key == TB_KEY_ARROW_LEFT){
                    option_box::current->change_focus(-1);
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
