#pragma once

class calendar{
    public:
        void render();
        void move_focus(int change);
    private:
        int focus= 0;
};
