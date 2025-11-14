/**
 * @file mushroom.cc
 * @brief Implementació de la classe Mushroom per als bolets del joc.
 */
#include "mushroom.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

// clang-format off
const vector<vector<vector<int>>> Mushroom::mushroom_sprite_normal_ = {
    // Sprite del bolet clàssic (Classic)
    {
        {_, _, _, _, _, _, o, o, o, o, _, _, _, _, _, _},
        {_, _, _, _, _, o, o, o, o, ñ, ñ, _, _, _, _, _},
        {_, _, _, _, o, o, o, o, ñ, ñ, ñ, ñ, _, _, _, _},
        {_, _, _, o, o, o, o, o, ñ, ñ, ñ, ñ, ñ, _, _, _},
        {_, _, o, o, o, o, o, o, o, o, ñ, ñ, o, o, _, _},
        {_, o, o, ñ, ñ, ñ, o, o, o, o, o, o, o, o, o, _},
        {_, o, ñ, ñ, ñ, ñ, ñ, o, o, o, o, o, o, o, o, _},
        {o, o, ñ, ñ, ñ, ñ, ñ, o, o, o, o, o, ñ, ñ, o, o},
        {o, o, ñ, ñ, ñ, ñ, ñ, o, o, o, o, o, ñ, ñ, ñ, o},
        {o, o, ñ, ñ, ñ, ñ, ñ, o, o, o, o, o, o, ñ, ñ, o},
        {o, o, o, o, o, o, o, o, o, o, o, o, o, o, o, o},
        {_, o, ñ, ñ, ñ, w, w, w, w, w, w, ñ, ñ, ñ, o, _},
        {_, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _},
        {_, _, _, w, w, w, w, w, w, w, w, o, w, _, _, _},
        {_, _, _, w, w, w, w, w, w, w, w, o, w, _, _, _},
        {_, _, _, _, w, w, w, w, w, w, o, w, _, _, _, _},
    },
    // Sprite del bolet follower (Follower)
    {
        {_, _, _, _, _, _, e, e, e, e, _, _, _, _, _},
        {_, _, _, _, _, e, e, e, e, j, j, _, _, _, _, _},
        {_, _, _, _, e, e, e, e, j, j, j, j, _, _, _, _},
        {_, _, _, e, e, e, e, e, j, j, j, j, j, _, _, _},
        {_, _, e, e, e, e, e, e, e, e, j, j, e, e, _, _},
        {_, e, e, j, j, j, e, e, e, e, e, e, e, e, e, _},
        {_, e, j, j, j, j, j, e, e, e, e, e, e, e, e, _},
        {e, e, j, j, j, j, j, e, e, e, e, e, j, j, e, e},
        {e, e, j, j, j, j, j, e, e, e, e, e, j, j, j, e},
        {e, e, j, j, j, j, j, e, e, e, e, e, e, j, j, e},
        {e, e, e, e, e, e, e, e, e, e, e, e, e, e, e, e},
        {_, e, j, j, j, w, w, w, w, w, w, j, j, j, e, _},
        {_, _, _, w, w, w, w, w, w, w, w, w, w, _, _, _},
        {_, _, _, w, w, w, w, w, w, w, w, e, w, _, _, _},
        {_, _, _, w, w, w, w, w, w, w, w, e, w, _, _, _},
        {_, _, _, _, w, w, w, w, w, w, e, w, _, _, _, _},
    }
};
// clang-format on

// Dibuixa el bolet a la finestra segons el seu tipus (Classic o Follower)
void Mushroom::paint(pro2::Window& window) const {
    int sprite_idx = static_cast<int>(type_);
    // El punt d'origen per pintar el bolet
    const Pt top_left = {pos_.x - 8, pos_.y - 15};
    paint_sprite(window, top_left, mushroom_sprite_normal_[sprite_idx], looking_left_);
}

// Aplica la física bàsica al bolet: gravetat, acceleració i moviment
void Mushroom::apply_physics_() {
    // Si està a terra, la velocitat vertical i acceleració es posen a 0
    if (grounded_) {
        speed_.y = 0;
        accel_.y = 0;
    }

    // Aplica gravetat
    const int gravity = 1;
    speed_.y += gravity;

    // Si hi ha acceleració temporal, s'aplica i es decrementa el temps restant
    if (accel_time_ > 0) {
        speed_.y += accel_.y;
        accel_time_--;
    }

    // Actualitza la posició segons la velocitat
    pos_.x += speed_.x;
    pos_.y += speed_.y;
}

// Retorna el rectangle que ocupa el bolet per a col·lisions
pro2::Rect Mushroom::get_rect() const {
    int w = mushroom_sprite_normal_[0].size();
    int h = mushroom_sprite_normal_.size();
    return pro2::Rect({pos_.x - w / 2, pos_.y - h - 1, pos_.x + w / 2, pos_.y});
}

// Fa saltar el bolet si està a terra (només si grounded_ = true)
void Mushroom::jump() {
    if (grounded_) {
        accel_.y = -6;
        grounded_ = false;
        accel_time_ = 2;
    }
}

// Comprova col·lisions amb tubs (pipes) i reacciona segons el tipus de bolet
void Mushroom::update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes) {
    for (auto it = pipes.begin(); it != pipes.end(); ++it) {
        if (collision(get_rect(), (*it)->get_rect())) {
            pro2::Rect pipe_rect = (*it)->get_rect();
            pro2::Rect mush_rect = get_rect();
            int side = (*it)->collision_side(mush_rect); 
            bool coll_y =  (mush_rect.top <= pipe_rect.top && pipe_rect.top <= mush_rect.bottom); 

            if (coll_y) {
                // Si col·lisiona per dalt, es posa a terra sobre el tub
                set_y(pipe_rect.top);
                set_grounded(true);
            } else {
                // Si és follower i col·lisiona lateralment, salta una mica per sobrepasar el tub
                if (type_ == MushroomType::Follower) {
                    if (side == -1 || side == 1) {
                        accel_.y = -5;
                        grounded_ = false;
                        accel_time_ = 1;
                    }
                } else {
                    // Si és clàssic, simplement canvia de direcció
                    speed_.x = -speed_.x;
                }
            }
        } 
    }
}

// Comprova si el bolet ha caigut sobre alguna plataforma i l'atura si és així
void Mushroom::update_platforms(pro2::Window& window, const std::set<Platform*>& platforms) {
    for (auto it = platforms.begin(); it != platforms.end(); ++it) {
        if ((*it)->has_crossed_floor_downwards(last_pos_, pos_)) {
            set_grounded(true);
            set_y((*it)->top());
        }
    }
}

// Actualitza el comportament del bolet follower per seguir Mario
void Mushroom::update_follower(pro2::Window& window, pro2::Pt mario_pos) {
    if (type_ == MushroomType::Follower) {
        // Mou el bolet cap a Mario en X
        if (mario_pos.x < pos_.x) speed_.x = -speed_base_.x;
        else if (mario_pos.x > pos_.x) speed_.x = speed_base_.x;
        else speed_.x = 0;
        
        int offset_y = 30;
        // Canvia l'estat segons la posició relativa a Mario
        if (state_ == FOLLOW_X){
            if (mario_pos.y < pos_.y - offset_y) state_ = DOWN;
            else if (mario_pos.y > pos_.y) state_ = UP;
        }
        else if (state_ == UP){
            if (mario_pos.y > pos_.y and speed_.x == 0) state_ = UP_FOLLOW; 
            else if (mario_pos.y < pos_.y - offset_y) state_ = DOWN;
            else state_ = FOLLOW_X;
        }
        else if (state_ == DOWN){
            if (mario_pos.y > pos_.y) {
                state_ = UP;
            }
            else if (mario_pos.y == pos_.y) state_ = FOLLOW_X;
        }
        else if (state_ == UP_FOLLOW){
            if (mario_pos.y == pos_.y) state_ = FOLLOW_X;
            else if (mario_pos.y < pos_.y) state_ = DOWN;
        }
        // Si està pujant, mou en X; si està baixant, fa saltar el bolet
        if (state_ == UP_FOLLOW) {
            speed_.x = speed_base_.x;
        }
        else if (state_ == DOWN) jump();   
    }
}

// Actualitza l'estat del bolet: moviment, col·lisions, comportament follower
void Mushroom::update(pro2::Window& window, const std::set<Platform*>& platforms, const std::set<Pipes*>& pipes, pro2::Pt mario_pos) {
    last_pos_ = pos_;

    // Si és follower, actualitza el seu comportament per seguir Mario
    update_follower(window, mario_pos);
    // Comprova col·lisions amb tubs
    update_pipes(window, pipes);

    // Actualitza la direcció de la mirada segons la velocitat
    if (speed_.x != 0) {
        looking_left_ = speed_.x < 0;
    }

    // Aplica la física (gravetat, moviment)
    apply_physics_();

    // Després de moure's, comprova si segueix a terra
    set_grounded(false);
    update_platforms(window, platforms);
}