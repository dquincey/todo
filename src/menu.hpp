#pragma once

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
        static inline typing_box* current;
        static inline std::vector<typing_box>* current_section;
        // static std::vector<std::vector<typing_box>> all_boxes;
        void render();
        void move_cursor(int change_x, int change_y);
        void newline();
        void backspace();
        void insert_character(char c);
        void toggle_typing();
        std::string& get_string();
        typing_box(int X, int Y, bool is_enabled, bool is_typing);
    private:
        bool typing = false;
        static inline const int base_length = 40;
        int x, y, size_x, size_y, cursor_x = 0, cursor_y = 0;
        std::vector<std::string> paragraph;
        void paragraph_to_text();
        std::string text = "";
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
