/**
 * @file pipes.hh
 * @brief Declaració de la classe Pipes per als tubs del joc.
 */

#ifndef PIPES_HH
#define PIPES_HH

#include <iostream>
#include "window.hh"
#include <vector>
#include "platform.hh"

/**
 * @class Pipes
 * @brief Classe que representa un tub (pipe) al mapa.
 */
class Pipes {
 private:
    pro2::Pt pos_, last_pos_;
    bool looking_left_ = false;
    static const std::vector<std::vector<int>> pipes_sprite_normal_;

 public:
    /**
     * @brief Constructor del tub.
     * @param pos Posició inicial del tub.
     * @pre Cap.
     * @post El tub queda inicialitzat a la posició indicada.
     */
    Pipes(pro2::Pt pos) : pos_(pos), last_pos_(pos) {}

    /**
     * @brief Pinta el tub a la finestra.
     * @param window Referència a la finestra on es pinta.
     * @pre La finestra ha d'estar inicialitzada.
     * @post El tub es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Retorna la posició actual del tub.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat del tub.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Estableix una nova coordenada Y per a la posició del tub.
     * @param y Nou valor per a la coordenada Y.
     * @pre Cap.
     * @post La coordenada Y del tub s'actualitza.
     */
    void set_y(int y) {
        pos_.y = y;
    }

    /**
     * @brief Obtè el rectangle que envolta el tub.
     * @return Rectangle amb les coordenades del tub.
     * @pre Cap.
     * @post No modifica l'estat del tub.
     */
    pro2::Rect get_rect() const {
        int w = pipes_sprite_normal_[0].size();
        int h = pipes_sprite_normal_.size();
        return pro2::Rect({pos_.x - w / 2, pos_.y - h/2 + 1, pos_.x + w / 2, pos_.y + h/2});
    }
    
    /**
     * @brief Determina el costat de col·lisió entre Mario i el tub.
     * @param mario_rect Rectangle de Mario.
     * @return -1 si col·lisió per l'esquerra, 1 per la dreta, 2 per dalt, 0 si no hi ha col·lisió.
     * @pre El rectangle de Mario ha d'estar ben format.
     * @post No modifica l'estat del tub.
     */
    int collision_side(const pro2::Rect& mario_rect) const;
};

#endif