/**
 * @file cloud.cc
 * @brief Implementació de la classe Cloud per als núvols decoratius del joc.
 */
#include "cloud.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

// clang-format off
const vector<vector<int>> Cloud::cloud_sprite_normal_ = {
    {_, _, h, h, h, _, _, _, h, h, _, _, _, _, _, _, h, h, h, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _},
    {_, h, w, w, w, h, _, h, w, w, h, h, _, _, h, h, w, w, w, h, _, _, h, _, _, _, h, h, _, _, _, _, _, h, h, _, _, h, h, h, _, _, _, _, _, _, _, _},
    {_, h, w, w, w, w, h, w, w, w, w, w, h, h, w, w, w, w, w, w, h, h, w, h, _, h, w, w, h, _, _, _, h, w, w, h, h, w, w, w, h, _, _, _, _, _, _, _},
    {h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, w, w, w, w, h, _, h, w, w, w, w, w, w, w, w, w, h, _, _, _, _, _, _},
    {h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, w, w, w, w, w, w, w, w, w, w, w, h, _, _, _, _, _},
    {h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, _, _, _, _},
    {_, h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, _, _, _},
    {_, h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, _, _, _},
    {_, _, h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, h, _, _},
    {_, _, h, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, w, c, c, w, w, w, w, w, w, h, _, _},
    {_, _, _, h, h, h, w, w, w, c, w, w, w, w, w, c, w, w, w, w, w, w, w, w, w, w, w, w, c, c, w, w, w, w, w, w, w, w, c, c, w, w, w, w, w, w, h, _},
    {_, _, _, _, _, h, h, w, w, w, c, c, w, w, w, c, c, c, c, w, c, w, w, w, w, w, w, w, w, w, c, c, c, w, w, h, w, w, c, c, c, w, w, w, w, w, w, h},
    {_, _, _, _, _, _, _, h, w, w, w, c, c, c, w, h, h, w, c, c, c, c, w, w, w, w, w, h, h, w, w, w, w, h, h, _, h, h, w, w, w, w, h, h, w, w, h, _},
    {_, _, _, _, _, _, _, _, h, h, w, w, w, w, h, _, _, h, h, w, w, w, w, w, w, h, h, _, _, h, h, h, h, _, _, _, _, _, h, h, h, h, _, _, h, h, _, _},
    {_, _, _, _, _, _, _, _, _, _, h, h, h, h, _, _, _, _, _, h, h, h, h, h, h, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _, _}
};
// clang-format on

void Cloud::paint(pro2::Window& window) const {
    int w = cloud_sprite_normal_[0].size();
    int h = cloud_sprite_normal_.size();
    const Pt top_left = {pos_.x - w / 2, pos_.y - h / 2 - 1};
    paint_sprite(window, top_left, cloud_sprite_normal_, false);
}

pro2::Rect Cloud::get_rect() const {
    int w = cloud_sprite_normal_[0].size();
    int h = cloud_sprite_normal_.size();
    return pro2::Rect({pos_.x - w / 2, pos_.y - h / 2, pos_.x + w / 2, pos_.y});
}