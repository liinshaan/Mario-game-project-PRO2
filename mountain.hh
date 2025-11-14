/**
 * @file mountain.hh
 * @brief Declaració de la classe Mountain per a les muntanyes decoratives del joc.
 */

#ifndef MOUNTAIN_HH
#define MOUNTAIN_HH

#include <iostream>
#include "window.hh"
#include <vector>
#include "platform.hh"

/**
 * @class Mountain
 * @brief Classe que representa una muntanya decorativa al mapa.
 */
class Mountain {
 private:
    pro2::Pt pos_, last_pos_;
    bool looking_left_ = false;
    static const std::vector<std::vector<int>> mountain_sprite_normal_;

 public:
    /**
     * @brief Constructor de la muntanya.
     * @param pos Posició inicial de la muntanya.
     * @pre Cap.
     * @post La muntanya queda inicialitzada a la posició indicada.
     */
    Mountain(pro2::Pt pos) : pos_(pos), last_pos_(pos) {}

    /**
     * @brief Pinta la muntanya a la finestra.
     * @param window Referència a la finestra on es pinta.
     * @pre La finestra ha d'estar inicialitzada.
     * @post La muntanya es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Retorna la posició actual de la muntanya.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat de la muntanya.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Retorna el rectangle que ocupa la muntanya.
     * @return Rectangle amb les coordenades de la muntanya.
     * @pre Cap.
     * @post No modifica l'estat de la muntanya.
     */
    pro2::Rect get_rect() const;
};

#endif