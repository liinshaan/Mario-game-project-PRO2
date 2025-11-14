/**
 * @file words.hh
 * @brief Sprites i funcions per pintar paraules a la finestra.
 */

#ifndef WORDS_HH
#define WORDS_HH

#include <vector>
#include "window.hh"
#include <string>
using namespace std;
using namespace pro2;

/**
 * @brief Vector de sprites per a les lletres majúscules (A-Z).
 */
// clang-format off
const std::vector<std::vector<std::vector<int>>> letters_sprites = {
{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
},
{
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, _},
},
{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, h},
    {_, h, h, h, _},
},
{
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, _},
},
{
    {h, h, h, h, h},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, h},
},
{
    {h, h, h, h, h},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
},
{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, _},
    {h, _, h, h, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},
{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
},
{
    {h, h, h, h, h},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {h, h, h, h, h},   
},
{
    {h, h, h, h, h},
    {_, _, _, h, _},
    {_, _, _, h, _},
    {_, _, _, h, _},
    {h, _, _, h, _},
    {h, _, _, h, _},
    {_, h, h, _, _},
},
{
    {h, _, _, _, h},
    {h, _, _, h, _},
    {h, _, h, _, _},
    {h, h, _, _, _},
    {h, _, h, _, _},
    {h, _, _, h, _},
    {h, _, _, _, h},
},
{
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, h},
},
{
    {h, _, _, _, h},
    {h, h, _, h, h},
    {h, _, h, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
},
{
    {h, _, _, _, h},
    {h, h, _, _, h},
    {h, _, h, _, h},
    {h, _, _, h, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
},
{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},
{
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
},
{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, h, _, h},
    {h, _, _, h, _},
    {_, h, h, _, h},
},
{
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, _},
    {h, _, h, _, _},
    {h, _, _, h, _},
    {h, _, _, _, h},
},
{
    {_, h, h, h, h},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {_, h, h, h, _},
    {_, _, _, _, h},
    {_, _, _, _, h},
    {h, h, h, h, _},
},
{
    {h, h, h, h, h},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
},
{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},
{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, _, h, _},
    {_, h, _, h, _},
    {_, _, h, _, _},
},
{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, h, _, h},
    {h, h, _, h, h},
    {h, h, _, h, h},
    {h, _, _, _, h},
},
{
    {h, _, _, _, h},
    {_, h, _, h, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, h, _, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
},
{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, _, h, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
},
{
    {h, h, h, h, h},
    {_, _, _, h, _},
    {_, _, h, _, _},
    {_, h, _, _, _},
    {h, _, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, h},
},
};
// clang-format on

/**
 * @brief Calcula l'índex de la lletra majúscula (A=0, ..., Z=25).
 * @param c Caràcter de la lletra majúscula.
 * @return Índex corresponent a la lletra (A=0, ..., Z=25).
 * @pre c ha de ser una lletra majúscula ('A'-'Z').
 * @post No modifica l'estat global.
 */
inline int letter_index(char c) {
    return std::toupper(c) - 'A';
}

/**
 * @brief Dibuixa una paraula a la finestra, utilitzant sprites de lletres majúscules.
 * @param window Finestra on es dibuixarà la paraula.
 * @param cam_pos Coordenades relatives a la posició de la càmera on es vol dibuixar la paraula.
 * @param word Paraula a dibuixar (només lletres majúscules i espais).
 * @param scale Factor d'escalat per la mida i separació de les lletres.
 * @pre La finestra ha d'estar inicialitzada. La paraula ha de contenir només lletres majúscules i espais.
 * @post La paraula es dibuixa a la finestra, lletra a lletra, amb l'escala indicada.
 */
inline void paint_word(pro2::Window& window, pro2::Pt cam_pos, const std::string& word, double scale) {
    for (size_t i = 0; i < word.size(); ++i) {
        char c = word[i];
        if (c == ' ') {
            cam_pos.x += scale * 6; // espacio entre palabras
            continue;
        }
        int idx = letter_index(c);
        if (idx >= 0 && idx < int(letters_sprites.size())) {
            pro2::Pt top_left = {window.camera_rect().left + cam_pos.x, window.camera_rect().top + cam_pos.y};
            paint_sprite_with_scale(window, top_left, letters_sprites[idx], false, 5);
        }
        cam_pos.x += scale * 6; // espacio entre letras
    }
}

#endif
