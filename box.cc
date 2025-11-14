/**
 * @file box.cc
 * @brief Implementació de la classe Box per a les caixes misterioses del joc.
 */
#include "box.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

// clang-format off
const vector<vector<vector<int>>> Box::boxes_sprite_normal_ = {
{
    {_, n, n, n, n, n, n, n, n, n, n, n, n, h}, 
    {n, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {n, u, h, u, u, n, n, n, n, u, u, h, u, h}, 
    {n, u, u, n, n, n, n, n, n, n, u, u, u, h}, 
    {n, u, u, n, n, h, h, h, h, n, n, h, u, h}, 
    {n, u, u, u, h, h, u, u, u, n, n, h, u, h}, 
    {n, u, u, u, u, u, u, n, n, n, h, h, u, h}, 
    {n, u, u, u, u, u, n, n, h, h, h, u, u, h}, 
    {n, u, u, u, u, u, n, n, h, u, u, u, u, h}, 
    {n, u, u, u, u, u, u, h, h, u, u, u, u, h}, 
    {n, u, u, u, u, u, n, n, u, u, u, u, u, h}, 
    {n, u, h, u, u, u, n, n, h, u, u, h, u, h}, 
    {n, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, h, h, h, h, h, h, h, h, h, h, h, h, h},   
},

{
    {_, n, n, n, n, n, n, n, n, n, n, n, n, h}, 
    {n, k, k, k, k, k, k, k, k, k, k, k, k, h}, 
    {n, k, h, k, k, n, n, n, n, k, k, h, k, h}, 
    {n, k, k, n, n, n, n, n, n, n, k, k, k, h}, 
    {n, k, k, n, n, h, h, h, h, n, n, h, k, h}, 
    {n, k, k, k, h, h, k, k, k, n, n, h, k, h}, 
    {n, k, k, k, k, k, k, n, n, n, h, h, k, h}, 
    {n, k, k, k, k, k, n, n, h, h, h, k, k, h}, 
    {n, k, k, k, k, k, n, n, h, k, k, k, k, h}, 
    {n, k, k, k, k, k, k, h, h, k, k, k, k, h}, 
    {n, k, k, k, k, k, n, n, k, k, k, k, k, h}, 
    {n, k, h, k, k, k, n, n, h, k, k, h, k, h}, 
    {n, k, k, k, k, k, k, k, k, k, k, k, k, h}, 
    {h, h, h, h, h, h, h, h, h, h, h, h, h, h},   
},

{
    {_, h, h, h, h, h, h, h, h, h, h, h, h, _}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, h, u, u, u, u, u, u, u, u, h, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {h, u, h, u, u, u, u, u, u, u, u, h, u, h}, 
    {h, u, u, u, u, u, u, u, u, u, u, u, u, h}, 
    {_, h, h, h, h, h, h, h, h, h, h, h, h, _}, 
},
};
// clang-format on

void Box::paint_box(pro2::Window& window, int num) const {
    int w = boxes_sprite_normal_[0].size();
    int h = boxes_sprite_normal_.size();
    const Pt top_left = {pos_.x - w / 2, pos_.y - h + 1};
    paint_sprite(window, top_left, boxes_sprite_normal_[num], false);
}

pro2::Rect Box::get_rect() const {
    int w = boxes_sprite_normal_[0].size();
    int h = boxes_sprite_normal_.size();
    return pro2::Rect({pos_.x - w / 2, pos_.y - h + 1, pos_.x + w / 2, pos_.y});
}

bool Box::is_touching_from_below(const pro2::Rect& mario, int vel_y) const {
    pro2::Rect box = get_rect();
    // Mario puja i creua el bottom de la caixa cap amunt
    return (box.left < mario.right && mario.left < box.right) && 
           (mario.top >= box.bottom && mario.top + vel_y < box.bottom) &&
           (vel_y < 0);
}

void Box::start_animation() {
    if (!animating_) {
        animating_ = true;
        animation_tick_ = 0;
    }
}

void Box::update_animation() {
    if (animating_) {
        int half = animation_duration_ / 2;
        if (animation_tick_ < half) {
            // puja
            pos_.y--;
        } else if (animation_tick_ < animation_duration_) {
            // baixa
            pos_.y++;
        } else {
            animating_ = false;
            animation_tick_ = 0;
        }
        animation_tick_++;
    }
}

int Box::animation_offset() const {
    // Puja en la primera meitat baixa en la segona 
    if (!animating_) return 0;
    int half = animation_duration_ / 2;
    if (animation_tick_ < half) {
        // puja
        return -animation_height_ * animation_tick_ / half;
    } else {
        // baixa
        return -animation_height_ * (animation_duration_ - animation_tick_) / half;
    }
}

bool Box::has_crossed_floor_downwards(pro2::Pt plast, pro2::Pt pcurr) const {
    pro2::Rect box = get_rect();
    return (box.left <= plast.x && plast.x <= box.right) && (box.left <= pcurr.x && pcurr.x <= box.right) &&
           (plast.y <= box.top && pcurr.y >= box.top);
}




