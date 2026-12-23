#pragma once

namespace state {

    enum state {
        MENU
    };

    extern state current;
    void inline switch_state(state s){
        current = s;
    }
}
