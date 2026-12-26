#pragma once

#include "draw.hpp"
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
        bool& get_open() ;
    private:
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

class todo_editor{
    public:
        void render();
        void change_focus(int change);
        void handle_event(tb_event* ev);
        void cycle_focus(int change);
        enum states {
            NAME_BOX,
            URGENCY_BOX,
        };
    private:
        typing_box name_box = typing_box(draw::middle_x(), draw::middle_y() - 2, true, true, "Name");
        option_box urgency_box = option_box(draw::middle_x(), draw::middle_y() + 1, false, {"1", "2", "3"}, "Urgency");
        int focus = 0;
};
