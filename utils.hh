/**
 * @file utils.hh
 * @brief Declaració de funcions utilitàries per a gràfics i col·lisions.
 */

#ifndef UTILS_HH
#define UTILS_HH

#include <vector>
#include <cmath>
#include "geometry.hh"
#include "colors.hh"
#include "window.hh"

/**
 * @class Utils
 * @brief Classe amb funcionalitats utils que poden ser utilitzats en altres estructures.
 */
namespace pro2 {
    
/**
 * @brief Dibuixa una línia horitzontal a la finestra.
 *
 * @param window Finestra on es dibuixa la línia.
 * @param xini Coordenada x inicial.
 * @param xfin Coordenada x final.
 * @param y Coordenada y.
 * @param color Color de la línia (opcional, si no es posa es considera `white`).
 * @pre La finestra ha d'estar inicialitzada.
 * @post Es dibuixa una línia horitzontal a la finestra.
 */
void paint_hline(pro2::Window& window, int xini, int xfin, int y, pro2::Color color = pro2::white);

/**
 * @brief Dibuixa una línia vertical a la finestra.
 *
 * @param window Finestra on es dibuixa la línia.
 * @param xini Coordenada x inicial.
 * @param xfin Coordenada x final.
 * @param y Coordenada y.
 * @param color Color de la línia (opcional, si no es posa es considera `white`).
 * @pre La finestra ha d'estar inicialitzada.
 * @post Es dibuixa una línia vertical a la finestra.
 */
void paint_vline(pro2::Window& window, int x, int yini, int yfin, pro2::Color color = pro2::white);

/**
 * @brief Dibuixa una imatge/textura a la finestra a partir d'una posició
 *
 * @param window Finestra a la que pintar
 * @param orig   Origen (cantonada de dalt a l'esquerra) del rectangle que forma el _sprite_
 * @param sprite Matriu de colors que representa la imatge (_sprite_).
 * @param mirror Si cal pintar girar la textura horitzontalment
 * @pre La finestra ha d'estar inicialitzada. La matriu sprite ha de ser vàlida.
 * @post Es dibuixa el sprite a la finestra.
 */
void paint_sprite(pro2::Window&                        window,
                  pro2::Pt                             orig,
                  const std::vector<std::vector<int>>& sprite,
                  bool                                 mirror);

/**
 * @brief Dibuixa un quadrat a la finestra especificada amb les propietats donades.
 * 
 * @param window Finestra a la que pintar
 * @param r Rectangle que defineix la posició i dimensions del quadrat.
 * @param color Color del quadrat 
 * @param size Mida del quadrat
 * @pre La finestra ha d'estar inicialitzada.
 * @post Es dibuixa un quadrat a la finestra.
 */
void paint_square(pro2::Window& window, pro2::Rect& r, pro2::Color color, int size);

/**
 * @brief Dibuixa un rectangle a la finestra especificada amb les propietats donades.
 * 
 * @param window Finestra a la que pintar
 * @param r Rectangle que defineix la posició i dimensions del quadrat.
 * @param color Color del rectangle 
 * @pre La finestra ha d'estar inicialitzada.
 * @post Es dibuixa un rectangle a la finestra.
 */
void paint_rect(pro2::Window& window, pro2::Rect& r, pro2:: Color color);

/**
 * @brief Comprova si dos rectangles colideixen.
 *
 * @param a Primer rectangle a comparar.
 * @param b Segon rectangle a comparar.
 * @return true si els rectangles colideixen, false en cas contrari.
 * @pre Els rectangles han d'estar ben formats.
 * @post No modifica l'estat dels rectangles.
 */
bool collision(const pro2::Rect& a, const pro2::Rect& b);

/**
 * @brief Dibuixa un píxel escalat a la finestra.
 *
 * @param window Finestra on es dibuixen els píxels.
 * @param pt Coordenades (x, y) del punt inicial on es començarà a dibuixar.
 * @param color Color que tindran els píxels dibuixats.
 * @param scale Factor d'escalat que determina la quantitat de píxels a dibuixar.
 * @pre La finestra ha d'estar inicialitzada.
 * @post Es dibuixa un píxel escalat a la finestra.
 */
void set_pixel_with_scale(pro2::Window& window, pro2::Pt pt, pro2::Color color, int scale);

/**
 * @brief Dibuixa un sprite a la finestra amb una escala i una opció de miratge.
 *
 * @param window Finestra on es dibuixarà el sprite.
 * @param orig Coordenades (x, y) del punt inicial on es començarà a dibuixar el sprite.
 * @param sprite Matriu de colors que representa la imatge (_sprite_).
 * @param mirror Si cal pintar girar la textura horitzontalment
 * @param scale Factor d'escalat que defineix la mida dels píxels dibuixats.
 * @pre La finestra ha d'estar inicialitzada. La matriu sprite ha de ser vàlida.
 * @post Es dibuixa el sprite escalat a la finestra.
 */
void paint_sprite_with_scale(pro2::Window&              window,
                            pro2::Pt                   orig,
                            const std::vector<std::vector<int>>& sprite,
                            bool                       mirror,
                            double scale);
}

// namespace pro2


#endif