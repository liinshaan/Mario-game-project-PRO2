/**
 * @file heart.hh
 * @brief Declaració de la classe Heart per a les vides del joc.
 */

#ifndef HEART_HH
#define HEART_HH

#include <iostream>
#include "window.hh"
#include <vector>
#include <list>
#include "platform.hh"

/**
 * @class Heart
 * @brief Classe que representa un cor (vida) a la pantalla.
 */
class Heart {
 private:
    pro2::Pt pos_, last_pos_;
    bool looking_left_ = false;
    static const std::vector<std::vector<int>> heart_sprite_normal_;

 public:
    /**
     * @brief Constructor del cor.
     * @param pos Posició inicial del cor.
     * @pre Cap.
     * @post El cor queda inicialitzat a la posició indicada.
     */
    Heart(pro2::Pt pos) : pos_(pos), last_pos_(pos) {}

    /**
     * @brief Pinta el cor a la finestra.
     * @param window Referència a la finestra on es pinta.
     * @pre La finestra ha d'estar inicialitzada.
     * @post El cor es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Pinta el cor a la finestra amb una escala determinada.
     * @param window Referència a la finestra on es pinta.
     * @param pos Posició on es pinta el cor.
     * @param scale Escala de dibuix del cor.
     * @pre La finestra ha d'estar inicialitzada.
     * @post El cor es dibuixa a la finestra amb l'escala indicada.
     */
    void paint_scaled(pro2::Window& window, pro2::Pt pos, double scale) const;

    /**
     * @brief Estableix la nova posició del cor.
     * @param pos Nova posició que es vol assignar al cor.
     * @pre Cap.
     * @post La posició del cor s'actualitza.
     */
    void set_pos(pro2::Pt pos) {
        pos_ = pos;
    }
};

#endif