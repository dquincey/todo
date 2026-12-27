#pragma once

#include "draw.hpp"
#include "state.hpp"
#include <string>
#include <functional>
#include <optional>
#include <vector>
class menu {
    public:
        static inline menu* current;
        static void switch_to(menu* m);
        void move_focus(int change);
        void confirm();
        void render();
        void set_commands(std::vector<std::function<void()>> c);
        inline int& get_focus() {return focus;}
        menu(std::vector<std::string> new_opts, bool enable, int X, int Y, int pad_x, int pad_y);
    private:
        int focus;
        std::vector<std::function<void()>> commands;
        std::vector<std::string> options;
        int x1, y1, x2, y2, padding_x, padding_y;
};

class typing_box{
    public:
        void render();
        void move_cursor(int change_x, int change_y);
        void newline();
        void backspace();
        void insert_character(char c);
        void toggle_typing();
        inline bool& is_typing() { return typing;}
        std::string& get_string();
        typing_box(int X, int Y, bool is_enabled, bool is_typing, std::string new_title = "");
        bool enabled;
    private:
        bool typing = false;
        std::string title;
        static inline const int base_length = 40;
        int x, y, cursor_x = 0, cursor_y = 0;
        std::vector<std::string> paragraph;
        void paragraph_to_text();
        std::string text = "";
};

class option_box {
    public:
        void render();
        void change_focus(int change);
        void toggle();
        const std::string& get_current_option() const;
        option_box(int X, int Y, bool is_enabled,std::vector<std::string> opts, std::string new_title = "");
        bool enabled;
        bool& get_open();
        inline const int& pos_plus_height(){
            return last_y;
        };
    private:
        int last_y;
        static inline const int base_length = 40;
        std::string title;
        std::string current_option;
        int x,y, focus = 0;
        std::vector<std::string> options;
        bool choosing = false;
};
class todo_menu {
    public:
        void render();
        void change_focus(int change);
        void new_todo();
        enum states{
            NORMAL,
            NEW_TODO,
            TYPING,
        };
        states current;
    private:
        int focus = 0;
};

class button {
    public:
        void render();
        void confirm();
        void set_command(std::function<void()> function);
        inline void set_position(const int& X, const int& Y){
            x = X;
            y = Y;
        }
        button(int X, int Y, std::string title, bool is_enabled);
        button(int X, int Y, std::string title, bool is_enabled, std::function<void()> function);
        bool enabled = false;
    private:
        std::function<void()> command;
        std::string text;
        int x , y;
};
class todo_editor{
    public:
        void render();
        void change_focus(int change);
        void handle_event(tb_event* ev);
        void cycle_focus(int change);
        enum states {
            NAME_BOX,
            URGENCY_BOX,
            CONFIRM_BUTTON,
        };
    private:
        typing_box name_box = typing_box(draw::middle_x(), draw::middle_y() - 2, true, true, "Name");
        option_box urgency_box = option_box(draw::middle_x(), draw::middle_y() + 1, false, {"1", "2", "3"}, "Urgency");
        button confirm_button = button(draw::middle_x(),draw::middle_y() + 4 , " Confirm ", false, [&](){state::current = state::MENU;});
        int focus = 0;
};
