#include "pipes.hh"
#include "utils.hh"
using namespace std;
using namespace pro2;

/**
 * @file pipes.cc
 * @brief Implementació de la classe Pipes per als tubs del joc.
 */
// clang-format off
const vector<vector<int>> Pipes::pipes_sprite_normal_ = {
    {h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h},
    {h, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, f, h},
    {h, q, q, q, f, f, f, f, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, f, f, q, f, f, f, f, f, q, f, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, f, f, h},
    {h, h, h, b , h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h, h},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, f, f, q, q, f, f, f, f, q, f, q, q, q, q, q, q, q, f, f, h, _, _, _, _},
    {_, _, _, _ , h, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, q, h, _, _, _, _},
};
// clang-format on

void Pipes::paint(pro2::Window& window) const {
    int w = pipes_sprite_normal_[0].size();
    int h = pipes_sprite_normal_.size();
    const Pt top_left = {pos_.x - w / 2, pos_.y - h / 2 + 1};
    paint_sprite(window, top_left, pipes_sprite_normal_, false);
}

// Devuelve -1 si colisión por la izquierda, 1 si por la derecha, 2 si por arriba, 0 si no hay colisión
int Pipes::collision_side(const pro2::Rect& mario_rect) const {
    pro2::Rect pipe_rect = get_rect();

    int overlap_left   = mario_rect.right - pipe_rect.left;
    int overlap_right  = pipe_rect.right - mario_rect.left;
    int overlap_top    = mario_rect.bottom - pipe_rect.top;
    int overlap_bottom = pipe_rect.bottom - mario_rect.top;

    int min_overlap = overlap_left;
    if (overlap_right < min_overlap) min_overlap = overlap_right;
    if (overlap_top < min_overlap)    min_overlap = overlap_top;
    if (overlap_bottom < min_overlap) min_overlap = overlap_bottom;

    if (min_overlap == overlap_left)   return -1; // Col·lisió per l'esquerra
    if (min_overlap == overlap_right)  return 1;  // Col·lisió per la dreta
    // Si no és ni esquerra ni dreta, es considera col·lisió per dalt
    return 2;  // Col·lisió per dalt
}