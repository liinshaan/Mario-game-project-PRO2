/**
 * @file cloud.hh
 * @brief Declaració de la classe Cloud per als núvols decoratius del joc.
 */

#ifndef CLOUD_HH
#define CLOUD_HH

#include <iostream>
#include "window.hh"
#include <vector>
#include "platform.hh"

/**
 * @class Cloud
 * @brief Classe que representa un núvol decoratiu al mapa.
 */
class Cloud {
 private:
    pro2::Pt pos_, last_pos_;
    bool looking_left_ = false;
    static const std::vector<std::vector<int>> cloud_sprite_normal_;

 public:
    /**
     * @brief Constructor del núvol.
     * @param pos Posició inicial del núvol.
     * @pre Cap.
     * @post El núvol queda inicialitzat a la posició indicada.
     */
    Cloud(pro2::Pt pos) : pos_(pos), last_pos_(pos) {}

    /**
     * @brief Pinta el núvol a la finestra.
     * @param window Referència a la finestra on es pinta.
     * @pre La finestra ha d'estar inicialitzada.
     * @post El núvol es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;
    
    /**
     * @brief Retorna la posició actual del núvol.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat del núvol.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Retorna el rectangle que ocupa el núvol.
     * @return Rectangle amb les coordenades del núvol.
     * @pre Cap.
     * @post No modifica l'estat del núvol.
     */
    pro2::Rect get_rect() const;
};

#endif