#pragma once

namespace state {

    enum state {
        MENU,
        TODO_LIST,
        EDITOR,
        CALENDAR,
    };

    inline state current = MENU;
    void inline switch_state(state s){
        current = s;
    }
}
