/**
 * @file mario.cc
 * @brief Implementació de la classe Mario i la seva lògica de moviment i col·lisions.
 */
#include "mario.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

// clang-format off
const vector<vector<int>> Mario::mario_sprite_normal_ = {
    {_, _, _, r, r, r, r, r, _, _, _, _},
    {_, _, r, r, r, r, r, r, r, r, r, _},
    {_, _, h, h, h, s, s, h, s, _, _, _},
    {_, h, s, h, s, s, s, h, s, s, s, _},
    {_, h, s, h, h, s, s, s, h, s, s, s},
    {_, h, h, s, s, s, s, h, h, h, h, _},
    {_, _, _, s, s, s, s, s, s, s, _, _},
    {_, _, r, r, b, r, r, r, _, _, _, _},
    {_, r, r, r, b, r, r, b, r, r, r, _},
    {r, r, r, r, b, b, b, b, r, r, r, r},
    {g, g, r, b, y, b, b, y, b, r, g, g},
    {g, g, g, b, b, b, b, b, b, g, g, g},
    {g, g, b, b, b, b, b, b, b, b, g, g},
    {_, _, b, b, b, _, _, b, b, b, _, _},
    {_, m, m, m, _, _, _, _, m, m, m, _},
    {m, m, m, m, _, _, _, _, m, m, m, m},
};
// clang-format on

// Pinta Mario a la finestra, tenint en compte la posició, escala i orientació
void Mario::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - width / 2, pos_.y - height + 1};
    paint_sprite_with_scale(window, top_left, mario_sprite_normal_, looking_left_, scale);
}

// Aplica la física bàsica a Mario (gravetat, acceleració, moviment)
void Mario::apply_physics_() {
    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    const int gravity = 1; 
    speed_.y += gravity;

    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

// Fa saltar Mario si està a terra
void Mario::jump() {
    if (grounded_) {
        accel_.y = -6;
        grounded_ = false;
        accel_time_ = 2;
    }
}

void Mario::update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes) {
    // Col·lisions amb tubs
    for (auto it = pipes.begin(); it != pipes.end(); ++it) {
        pro2::Rect pipe_rect = (*it)->get_rect();
        pro2::Rect mario_rect = get_rect();
    
        if (collision(pipe_rect, mario_rect)) {
            int side = (*it)->collision_side(mario_rect);
            if (side == -1) { // esquerra
                pos_.x = pipe_rect.left - width / 2;
                speed_.x = 0;
            } else if (side == 1) { // dreta
                pos_.x = pipe_rect.right + width / 2;
                speed_.x = 0;
            } else if (side == 2) { // dalt
                set_grounded(true);
                pos_.y = pipe_rect.top;
                speed_.y = 0;
            }
        }
    }
}

void Mario::update_platforms(pro2::Window& window, const std::set<Platform*>& platform) {
    // Col·lisions amb plataformes
    for (auto it = platform.begin(); it != platform.end(); ++it) {
        if ((*it)->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y((*it)->top());
        }
    }
}

void Mario::update_boxes(pro2::Window& window, const std::set<Box*>& boxes) {
    // Col·lisions amb caixes (des de sota)
    for (Box* box : boxes) {
        pro2::Rect box_rect = box->get_rect();
        pro2::Rect mario_rect = get_rect();
    
        // Col·lisió des de sota: usa el mètode de la caixa
        if (box->is_touching_from_below(mario_rect, last_pos_.y - pos_.y)) {
            pos_.y = box_rect.bottom + 25;
            if (speed_.y < 0) speed_.y = 0;
        }
        // Mario trepitja la caixa 
        if (box->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y(box_rect.top);
        }
    }
}

// Actualitza l'estat de Mario segons les tecles premudes i les col·lisions
void Mario::update(pro2::Window& window, const std::set<Platform*>& platform, const std::set<Pipes*>& pipes, const std::set<Box*>& boxes) {
    last_pos_ = pos_;
    if (window.is_key_down(key_jump_)) {
        jump();
    }

    speed_.x = 0; 
    if (window.is_key_down(key_left_)) {
        speed_.x = -4;
    } else if (window.is_key_down(key_right_)) {
        speed_.x = 4;
    }
    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }

    apply_physics_();
    set_grounded(false);

    update_pipes(window, pipes);
    update_platforms(window, platform);
    update_boxes(window, boxes);
}

// Actualitza la posició segura de Mario (per tornar-hi si cau)
void Mario::update_safe_position() {
    if (is_grounded() && speed_.y == 0) {
        last_safe_pos_ = pos_;
    }
}

// Retorna el rectangle que ocupa Mario segons la seva posició i escala
pro2::Rect Mario::get_rect() {
    int w = mario_sprite_normal_[0].size() * scale;
    int h = mario_sprite_normal_.size() * scale;
    // left, top, right, bottom;
    return pro2::Rect({pos_.x - w / 2, pos_.y - h + 1, pos_.x + w / 2, pos_.y});
}

// Canvia la mida de Mario
void Mario::change_size() {
    if(grown) scale = 1.0;
    else scale = 1.5;
    grown = !grown;
    width = width * scale;
    height = height * scale;
}