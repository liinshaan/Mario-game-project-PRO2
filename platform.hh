/**
 * @file platform.hh
 * @brief Declaració de la classe Platform per a les plataformes del joc.
 */

#ifndef PLATFORM_HH
#define PLATFORM_HH

#include <vector>
#include "window.hh"

/**
 * @class Platform
 * @brief Classe que representa una plataforma del mapa.
 */
class Platform {
 private:
 	pro2::Pt topleft_, bottomright_;
    int left_, right_, top_, bottom_;

	static const std::vector<std::vector<int>> platform_texture_;

 public:
    /**
     * @brief Constructor per defecte (plataforma buida).
     * @pre Cap.
     * @post Plataforma inicialitzada amb coordenades zero.
     */
    Platform() : left_(0), right_(0), top_(0), bottom_(0) {}

    /**
     * @brief Constructor amb coordenades.
     * @param left Coordenada esquerra.
     * @param right Coordenada dreta.
     * @param top Coordenada superior.
     * @param bottom Coordenada inferior.
     * @pre Cap.
     * @post Plataforma inicialitzada amb les coordenades donades.
     */
    Platform(int left, int right, int top, int bottom)
        : left_(left), right_(right), top_(top), bottom_(bottom) {}

    /**
     * @brief Pinta la plataforma a la finestra.
     * @param window Referència a la finestra.
     * @pre La finestra ha d'estar inicialitzada.
     * @post La plataforma es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Comprova si un objecte ha travessat la plataforma de dalt a baix.
     * @param plast Posició anterior de l'objecte.
     * @param pcurr Posició actual de l'objecte.
     * @return true si ha travessat la plataforma, false altrament.
     * @pre Les posicions han de ser vàlides.
     * @post No modifica l'estat de la plataforma.
     */
    bool has_crossed_floor_downwards(pro2::Pt plast, pro2::Pt pcurr) const;

    /**
     * @brief Retorna la coordenada superior de la plataforma.
     * @pre Cap.
     * @post No modifica l'estat de la plataforma.
     */
    int top() const {
        return top_;
    }

    /**
     * @brief Retorna la coordenada inferior de la plataforma.
     * @pre Cap.
     * @post No modifica l'estat de la plataforma.
     */
    int bottom() const {
        return bottom_;
    }
    
    /**
     * @brief Retorna la coordenada esquerra de la plataforma.
     * @pre Cap.
     * @post No modifica l'estat de la plataforma.
     */
    int left() const {
        return left_;
    }
    
    /**
     * @brief Retorna la coordenada dreta de la plataforma.
     * @pre Cap.
     * @post No modifica l'estat de la plataforma.
     */
    int right() const {
        return right_;
    }

    /**
     * @brief Retorna el rectangle que ocupa la plataforma.
     * @return Rectangle amb les coordenades de la plataforma.
     * @pre Cap.
     * @post No modifica l'estat de la plataforma.
     */
    pro2::Rect get_rect() const {
        return pro2::Rect{left_, top_, right_, bottom_};
    }

};

#endif