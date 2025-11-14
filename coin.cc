/**
 * @file coin.cc
 * @brief Implementació de la classe Coin per a les monedes del joc.
 */
#include "coin.hh"
#include "utils.hh"
#include "mario.hh"
using namespace pro2;
using namespace std;

// clang-format off
const vector<vector<int>> Coin::coin_sprite_normal_ = {
    // Sprite de la moneda (matriu de colors)
    {_, _, _, _, h, h, h, h, _, _, _, _},
    {_, _, h, h, w, w, w, w, h, h, _, _},
    {_, h, w, w, w, h, t, t, t, t, h, _},
    {_, h, w, t, t, w, w, w, t, t, h, _},
    {h, w, t, t, w, t, t, h, t, t, l, h},
    {h, w, t, t, w, t, t, h, t, t, l, h},
    {h, w, t, t, w, t, t, h, t, t, l, h},
    {h, w, t, t, w, t, t, h, t, t, l, h},
    {_, h, t, t, t, h, h, t, t, l, h, _},
    {_, h, t, t, t, t, t, t, l, l, h, _},
    {_, _, h, h, t, l, l, l, l, h, _, _},
    {_, _, _, _, h, h, h, h, _, _, _, _},
};
// clang-format on

// Dibuixa la moneda a la finestra
void Coin::paint(pro2::Window& window) const {
    const Pt top_left = {pos_.x - 8, pos_.y - 10};
    paint_sprite(window, top_left, coin_sprite_normal_, looking_left_);
}

// Aplica la física bàsica a la moneda: gravetat, acceleració i moviment
void Coin::apply_physics_() {
    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    const int gravity = 1;  // gravity = 1 pixel / frame_time^2
    speed_.y += gravity;

    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

// Comprova col·lisions amb tubs (pipes) i reacciona
void Coin::update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes) {
    for (auto it = pipes.begin(); it != pipes.end(); ++it) {
        if (collision(get_rect(),(*it)->get_rect())) {
            pro2::Rect pipe_rect = (*it)->get_rect();
            pro2::Rect coin_rect = get_rect();
            // Comprova si la col·lisió és per dalt
            bool coll_y =  (coin_rect.top <= pipe_rect.top && pipe_rect.top <= coin_rect.bottom); 

            if (coll_y) {
                set_y(pipe_rect.top);
                set_grounded(true);
            } else {
                // Si la col·lisió és lateral, canvia de direcció
                speed_.x = -speed_.x;
            }
        }
    }
}

// Comprova si la moneda ha caigut sobre alguna plataforma
void Coin::update_platforms(pro2::Window& window, const std::set<Platform*>& platforms) {
    for (auto it = platforms.begin(); it != platforms.end(); ++it) {
        if ((*it)->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y((*it)->top());
        }
    }
}

// Actualitza l'estat de la moneda (moviment, col·lisions, vida temporal)
void Coin::update(pro2::Window& window, const std::set<Platform*>& platforms, const std::set<Pipes*>& pipes) {
    last_pos_ = pos_;
    
    update_pipes(window, pipes);
    
    // Actualitza la direcció de la mirada
    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }
    
    // Si la moneda és temporal, gestiona el seu temps de vida i no aplica física
    if (temporary_) {
        if (lifetime_frames_ > 0) {
            --lifetime_frames_;
        }
        return;
    }
    
    // Aplica la física (gravetat, moviment)
    set_grounded(false);
    apply_physics_();
    update_platforms(window, platforms);
}




