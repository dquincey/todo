#include "draw.hpp"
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

    menu main = menu({"Create TODO", "List TODOs","Quit"}, true, draw::middle_x(), draw::middle_y(), 10, 3);

    main.set_commands({
        [](){running = false; },
        [](){running = false;},
        [](){running = false; },
    });

    tb_event ev;

    files::read_file();

    while(running){
        tb_clear();

        menu::current->render();

        tb_present();

        tb_poll_event(&ev);

        if (ev.ch == 'q'){
            break;
        }
        if (ev.ch == 'j'){
            menu::current->move_focus(1);
        }
        if (ev.ch == 'k'){
            menu::current->move_focus(-1);
        }
        if (ev.key == TB_KEY_ENTER){
            menu::current->confirm();
        }
    }
    files::log.close();
    tb_shutdown();
}
