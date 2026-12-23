#pragma once

#include <optional>
#include <string>
#include "termbox2.h"
#include <cmath>
namespace draw {
    const inline int middle_y() {
        return static_cast<int>(std::round(tb_height() * 0.5));
    }

    const inline int middle_x() {
        return static_cast<int>(std::round(tb_width() * 0.5));
    }
void draw_square(int x1, int y1, int x2, int y2, std::optional<std::string> title = std::nullopt);
    void draw_week();
    void draw_todos();
}
