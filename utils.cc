/**
 * @file utils.cc
 * @brief Funcions utilitàries per a gràfics i col·lisions del joc.
 */
#include "utils.hh"
using namespace std;

namespace pro2 {

void paint_hline(pro2::Window& window, int xini, int xfin, int y, Color color) {
    for (int x = xini; x <= xfin; x++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_vline(pro2::Window& window, int x, int yini, int yfin, Color color) {
    for (int y = yini; y <= yfin; y++) {
        window.set_pixel({x, y}, color);
    }
}

void paint_sprite(pro2::Window&              window,
                  pro2::Pt                   orig,
                  const vector<vector<int>>& sprite,
                  bool                       mirror) {
    for (int i = 0; i < sprite.size(); i++) {
        const vector<int>& line = sprite[i];
        for (int j = 0; j < line.size(); j++) {
            const int _j = mirror ? line.size() - j - 1 : j;
            if (line[_j] >= 0) {
                window.set_pixel({orig.x + j, orig.y + i}, line[_j]);
            }
        }
    }
}

void paint_square(pro2::Window& window, pro2::Rect& r, pro2::Color color, int size) {
    // top and bottom line
    for (int i = 0; i < size; ++i) {
        paint_hline(window, r.left, r.right, r.top + i, color);
        paint_hline(window, r.left, r.right, r.bottom - i - 1, color);
    }

    // left and right line 
    for (int i = 0; i < size; ++i) {
        paint_vline(window, r.left + i, r.top, r.bottom, color);
        paint_vline(window, r.right - i - 1, r.top, r.bottom, color);
    }
}

void paint_rect(pro2::Window& window, pro2::Rect& r, pro2:: Color color) {
    for (int x = r.left; x < r.right; ++x) {
        for (int y = r.top; y < r.bottom; ++y) {
            window.set_pixel({x, y}, color);
        }
    }
}

bool collision(const pro2::Rect& a, const pro2::Rect& b) {
    bool coll_x = (a.left <= b.left && b.left <= a.right) || (b.left <= a.left && a.left <= b.right);
    bool coll_y =  (a.top <= b.top && b.top <= a.bottom) || (b.top <= a.top && a.top <= b.bottom);
    return coll_x && coll_y;
}


void set_pixel_with_scale(pro2::Window& window, pro2::Pt pt, pro2::Color color, double scale) {    
    for (int i = 0; i < scale; i++) {
        for (int j = 0; j < scale; j++) {
            window.set_pixel({pt.x + j, pt.y + i}, color);
        }
    }
}

void paint_sprite_with_scale(pro2::Window&              window,
                             pro2::Pt                   orig,
                             const vector<vector<int>>& sprite,
                             bool                       mirror,
                             double scale) {
    for (int i = 0; i < sprite.size(); i++) {
        const vector<int>& line = sprite[i];
        for (int j = 0; j < line.size(); j++) {
            const int _j = mirror ? line.size() - j - 1 : j;
            if (line[_j] >= 0) {
                int x = std::round(double(orig.x) + double(j) * scale);
                int y = std::round(double(orig.y) + double(i) * scale);
                set_pixel_with_scale(window, {x, y}, line[_j], scale);
            }
        }
    }
}

}