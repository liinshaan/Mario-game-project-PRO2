/**
 * @file text_render.hh
 * @brief Sprites i funcions per pintar números a la finestra.
 */

#ifndef TEXT_RENDER_HH
#define TEXT_RENDER_HH

#include <vector>
#include "window.hh"
using namespace std;
using namespace pro2;

// clang-format off
const std::vector<std::vector<std::vector<int>>> numbers_sprites = {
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
    {_, _, h, _, _},
    {_, h, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, h, h, h, _},
},

{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {_, _, _, h, _},
    {_, _, h, _, _},
    {_, h, _, _, _},
    {h, _, _, _, _},
    {h, h, h, h, h},
},

{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {_, _, _, _, h},
    {_, h, h, h, _},
    {_, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},

{
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {h, h, h, h, h},
    {_, _, _, _, h},
    {_, _, _, _, h},
    {_, _, _, _, h},
},

{
    {h, h, h, h, h},
    {h, _, _, _, _},
    {h, h, h, h, _},
    {_, _, _, _, h},
    {_, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},

{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, _},
    {h, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},

{
    {h, h, h, h, h},
    {_, _, _, _, h},
    {_, _, _, h, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
    {_, _, h, _, _},
},

{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},

{
    {_, h, h, h, _},
    {h, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, h},
    {_, _, _, _, h},
    {h, _, _, _, h},
    {_, h, h, h, _},
},

};
// clang-format on

/**
 * @brief Dibuixa un número a la finestra utilitzant un sprite.
 * 
 * @param window Finestra on es dibuixarà el número.
 * @param cam_pos Coordenades relatives a la posició de la càmera on es vol dibuixar el número.
 * @param num El número que es vol dibuixar.
 * @pre La finestra ha d'estar inicialitzada i num ha d'estar entre 0 i 9.
 * @post El número es dibuixa a la finestra a la posició indicada.
 */
inline void paint_one_number(pro2::Window& window, pro2::Pt cam_pos, int num) {
    pro2::Pt top_left = {window.camera_rect().left + cam_pos.x, window.camera_rect().top + cam_pos.y};
    paint_sprite_with_scale(window, top_left, numbers_sprites[num], false, 3);
}

/**
 * @brief Dibuixa un número amb múltiples xifres a la finestra.
 *
 * @param window Finestra on es dibuixarà el número.
 * @param cam_pos Coordenades relatives a la posició de la càmera on es vol dibuixar el número.
 * @param num El número que es vol dibuixar. 
 * @param scale Factor d'escalat que determina la mida dels píxels i el separador entre les xifres.
 * @pre La finestra ha d'estar inicialitzada i num ha de ser un enter positiu.
 * @post El número es dibuixa a la finestra, xifra a xifra, amb l'escala indicada.
 */
inline void paint_number(pro2::Window& window, pro2::Pt cam_pos, int num, double scale) {
    std::string str = std::to_string(num);
    for(int i = 0; i < str.size(); ++i){
        int num = str[i] - '0';
        paint_one_number(window, cam_pos, num);
        // espai entre les poscions dels números  
        cam_pos.x += scale * 6;
    }  
}
#endif

