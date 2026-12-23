#pragma once

#include <string>
#include <functional>
#include <optional>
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
class todo_menu {
    public:
        void render();
        void change_focus(int change);
    private:
        int focus = 0;
};
