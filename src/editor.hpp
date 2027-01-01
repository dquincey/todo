#pragma once
#include "draw.hpp"
#include "menu.hpp"
#include "time.hpp"
#include <optional>

class todo_editor{
    public:
        void render();
        void change_focus(int change);
        void handle_event(tb_event* ev);
        void cycle_focus(int change);
        enum class mode {
            EDITING,
            CREATING,
        };
        void start_editor(std::optional<int> todo_index = std::nullopt);
        enum states {
            NAME_BOX,
            DAY_BOX,
            MONTH_BOX,
            YEAR_BOX,
            URGENCY_BOX,
            CONFIRM_BUTTON,
        };
        void confirm();
    private:
        typing_box name_box = typing_box(draw::middle_x(), draw::middle_y() - 2, true, true, "Name");
        option_box day_box = option_box(draw::middle_x(), draw::middle_y() + 1, false, Time::get_days_for_month(7), "Day");
        option_box month_box= option_box(draw::middle_x(), draw::middle_y() + 4, false, Time::get_months(), "Month");
        typing_box year_box= typing_box(draw::middle_x(), draw::middle_y() + 7, false, false,"Year" );
        option_box urgency_box = option_box(draw::middle_x(), draw::middle_y() + 10, false, {"1", "2", "3"}, "Urgency");
        button confirm_button = button(draw::middle_x(),draw::middle_y() + 13, " Confirm ", false,
            [&](){
                confirm();
                state::current = state::MENU;
            }
        );
        int focus = 0;
        mode current_mode;
        int editing_index = 0;
        void enable_to_focus();
};
