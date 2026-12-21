#define TB_IMPL
#include "termbox2.h"
#include "json.hpp"

using nlohmann::json;

bool running = true;

int main(){
    tb_init();
    tb_event ev;

    while(running){
        tb_clear();
        tb_present();

        tb_poll_event(&ev);
        if (ev.ch == 'q'){
            break;
        }
    }
    tb_shutdown();
}
