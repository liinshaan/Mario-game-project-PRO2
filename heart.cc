/**
 * @file heart.cc
 * @brief Implementació de la classe Heart per a les vides del joc.
 */
#include "heart.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

// clang-format off
const vector<vector<int>> Heart::heart_sprite_normal_ = {
    {_, _, r, r, _, r, r, _, _},
    {_, r, i, i, r, i, i, r, _},
    {r, i, i, i, i, i, i, i, r},
    {r, i, i, i, i, i, i, i, r},
    {_, r, i, i, i, i, i, r, _},
    {_, _, r, i, i, i, r, _, _},
    {_, _, _, r, i, r, _, _, _},
    {_, _, _, _, r, _, _, _, _},
};
// clang-format on

void Heart::paint(pro2::Window& window) const {
    int w = heart_sprite_normal_.size();
    int h = heart_sprite_normal_[0].size();
    const Pt top_left = {pos_.x - w / 2, pos_.y - h / 2 - 1};
    paint_sprite(window, top_left, heart_sprite_normal_, false);
}

void Heart::paint_scaled(pro2::Window& window, pro2::Pt pos, double scale) const {
    paint_sprite_with_scale(window, pos, heart_sprite_normal_, false, scale);
}




