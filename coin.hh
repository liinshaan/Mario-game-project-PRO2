/**
 * @class Coin
 * @file coin.hh
 * @brief Classe que representa una moneda al joc.
 */

#ifndef COIN_HH
#define COIN_HH

#include <iostream>
#include "window.hh"
#include <vector>
#include <set>
#include "platform.hh"
#include "pipes.hh"
#include <stack>

/**
 * @class Coin
 * @brief Classe que representa una moneda al joc.
 */
class Coin {
 private:
    pro2::Pt pos_, last_pos_;
    pro2::Pt speed_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int      accel_time_ = 0;

    bool grounded_ = false;
    bool looking_left_ = false;

    /**
     * @brief Aplica la física a la moneda (gravetat, acceleració, moviment).
     */
    void apply_physics_();
    static const std::vector<std::vector<int>> coin_sprite_normal_;

    int lifetime_frames_ = 0;
    bool to_remove_ = false;
    bool temporary_ = false; // true si es de mistery box

    int value_ = 1; // Valor de la moneda

    /**
     * @brief Actualitza col·lisions amb tubs.
     * @param window Referència a la finestra.
     * @param pipes Conjunt de tubs del nivell.
     * @pre La finestra i el conjunt de tubs han d'estar inicialitzats.
     * @post Pot modificar la posició i estat de la moneda segons col·lisions amb tubs.
     */
    void update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes);

    /**
     * @brief Actualitza col·lisions amb plataformes.
     * @param window Referència a la finestra.
     * @param platforms Conjunt de plataformes del nivell.
     * @pre La finestra i el conjunt de plataformes han d'estar inicialitzats.
     * @post Pot modificar la posició i estat de la moneda segons col·lisions amb plataformes.
     */
    void update_platforms(pro2::Window& window, const std::set<Platform*>& platforms);

 public:
    /**
     * @brief Constructor de la moneda.
     * @param pos Posició inicial.
     * @param speed_ Velocitat inicial.
     * @param value Valor de la moneda.
     * @pre Cap.
     * @post La moneda queda inicialitzada amb la posició, velocitat i valor indicats.
     */
    Coin(pro2::Pt pos, pro2::Pt speed_, int value = 1)
        : pos_(pos), last_pos_(pos), speed_(speed_), value_(value) {}

    /**
     * @brief Pinta la moneda a la finestra.
     * @param window Referència a la finestra.
     * @pre La finestra ha d'estar inicialitzada.
     * @post La moneda es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Retorna la posició actual de la moneda.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Retorna la velocitat actual de la moneda.
     * @return Punt amb la velocitat.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    pro2::Pt speed() const { 
        return speed_; 
    }

    /**
     * @brief Estableix una nova coordenada Y per a la posició de la moneda.
     * @param y Nou valor per a la coordenada Y.
     * @pre Cap.
     * @post La coordenada Y de la moneda s'actualitza.
     */
    void set_y(int y) {
        pos_.y = y;
    }

    /**
     * @brief Estableix si la moneda està a terra.
     * @param grounded Valor booleà.
     * @pre Cap.
     * @post L'estat de grounded de la moneda s'actualitza i la velocitat vertical es posa a 0 si grounded és true.
     */
    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    /**
     * @brief Estableix la vida temporal de la moneda (en frames).
     * @param frames Nombre de frames que viurà la moneda.
     * @pre frames >= 0.
     * @post La moneda es marca com a temporal i s'actualitza el nombre de frames de vida.
     */
    void set_lifetime(int frames) {
        lifetime_frames_ = frames; 
        temporary_ = true;
    }

    /**
     * @brief Indica si la moneda s'ha d'eliminar.
     * @return true si s'ha d'eliminar, false altrament.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    bool to_remove() const {
        return to_remove_; 
    }

    /**
     * @brief Indica si la moneda és temporal (de mistery box).
     * @return true si és temporal, false altrament.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    bool is_temporary() const { 
        return temporary_; 
    }

    /**
     * @brief Retorna els frames de vida restants (només per monedes temporals).
     * @return Nombre de frames restants.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    int lifetime_frames() const {
        return lifetime_frames_; 
    } 

    /**
     * @brief Retorna el valor de la moneda.
     * @return Valor de la moneda.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    int value() const { 
        return value_; 
    }

    /**
     * @brief Actualitza l'estat de la moneda (moviment, col·lisions, vida).
     * @param window Referència a la finestra.
     * @param platforms Plataformes del nivell.
     * @param pipes Tubs del nivell.
     * @pre La finestra ha d'estar inicialitzada. Les plataformes i tubs han d'estar correctament inicialitzats.
     * @post L'estat de la moneda pot veure's modificat (posició, vida, col·lisions).
     */
    void update(pro2::Window& window, const std::set<Platform*>& platforms, const std::set<Pipes*>& pipes);

    /**
     * @brief Obtè el rectangle que envolta la moneda.
     * @return Rectangle amb les coordenades de la moneda.
     * @pre Cap.
     * @post No modifica l'estat de la moneda.
     */
    pro2::Rect get_rect() const {
        int w = coin_sprite_normal_.size();
        int h = coin_sprite_normal_[0].size();
        return pro2::Rect({pos_.x - w / 2, pos_.y - h - 1, pos_.x + w / 2, pos_.y});
    }
};

#endif