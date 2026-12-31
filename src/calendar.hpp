#pragma once

class day_editor{
    public:
        void render();
};
class calendar{
    public:
        day_editor day_view;
        void render();
        void move_focus(int change);
    private:
        int focus= 0;
};
