#pragma once

#include <optional>
#include <string>
#include "termbox2.h"
#include <cmath>
#include <vector>
namespace draw {
    const inline int middle_y() {
        return static_cast<int>(std::round(tb_height() * 0.5));
    }

    const inline int middle_x() {
        return static_cast<int>(std::round(tb_width() * 0.5));
    }
void draw_square(int x1, int y1, int x2, int y2, int colour = TB_GREEN, std::optional<std::string> title = std::nullopt,
int title_colour = TB_GREEN, bool centered = false, bool fill = false);
void draw_week();
void draw_todos();
void draw_centered_bordered_text(std::string text, int y,  int square_colour = TB_GREEN,int fg = TB_DEFAULT, int bg = TB_DEFAULT);
void draw_centered_text(std::string text, int y, int fg = TB_DEFAULT, int bg = TB_DEFAULT);
void draw_paragraph(int x,int y,std::vector<std::string> paragraph);
void draw_line_with_text(int x1, int x2, int y, int colour, std::string text, int text_colour);

void draw_vertical_line_with_text(int top, int bottom, int x, int colour, std::string text, int text_colour, int offset = 0);
uintattr_t random_color(const std::vector<uintattr_t>& exclude);
}
