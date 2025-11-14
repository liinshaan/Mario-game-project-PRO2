/**
 * @file mushroom.hh
 * @brief Declaració de la classe Mushroom per als bolets del joc.
 */

#ifndef MUSHROOM_HH
#define MUSHROOM_HH

#include <iostream>
#include <vector>
#include <set>
#include "platform.hh"
#include "window.hh"
#include "pipes.hh"

/**
 * @brief Tipus de bolet (mushroom).
 * Classic: bolet que fa créixer Mario.
 * Follower: bolet que persegueix Mario i li treu una vida.
 */
enum class MushroomType {
    Classic = 0,
    Follower = 1
};

/**
 * @class Mushroom
 * @brief Classe que representa un bolet (mushroom) al joc.
 */
class Mushroom {
    
    enum MushroomState {
        FOLLOW_X, // El Mushroom i el Mario estan en la mateixa y 
        UP,
        UP_FOLLOW, // Està a dalt i segueix cap a la dreta fins al final de la plataforma
        DOWN
    };

 private:
    pro2::Pt pos_, last_pos_;
    pro2::Pt speed_ = {0, 0};
    pro2::Pt speed_base_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int      accel_time_ = 0;

    bool grounded_ = false;
    bool looking_left_ = false;
    MushroomState state_ = FOLLOW_X;

    /**
     * @brief Aplica la física al bolet (gravetat, acceleració, moviment).
     * @pre Cap.
     * @post Actualitza la posició i velocitat del bolet segons la física.
     */
    void apply_physics_();

    MushroomType type_; // tipus de bolet

     /**
     * @brief Actualitza col·lisions amb tubs.
     * @param window Referència a la finestra.
     * @param pipes Conjunt de tubs del nivell.
     * @pre La finestra i el conjunt de tubs han d'estar inicialitzats.
     * @post Pot modificar la posició i estat del bolet segons col·lisions amb tubs.
     */
    void update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes);

    /**
     * @brief Actualitza col·lisions amb plataformes.
     * @param window Referència a la finestra.
     * @param platforms Conjunt de plataformes del nivell.
     * @pre La finestra i el conjunt de plataformes han d'estar inicialitzats.
     * @post Pot modificar la posició i estat del bolet segons col·lisions amb plataformes.
     */
    void update_platforms(pro2::Window& window, const std::set<Platform*>& platforms);

    /**
     * @brief Actualitza el comportament del bolet follower per seguir Mario.
     * @param window Referència a la finestra.
     * @param mario_pos Posició actual de Mario.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Pot modificar la velocitat i estat del bolet follower.
     */
    void update_follower(pro2::Window& window, pro2::Pt mario_pos);

 public: 
    /**
     * @brief Constructor del bolet.
     * @param pos Posició inicial.
     * @param speed Velocitat inicial.
     * @param type Tipus de bolet (0 = Classic, 1 = Follower).
     * @pre Cap.
     * @post El bolet queda inicialitzat amb la posició, velocitat i tipus indicats.
     */
    Mushroom(pro2::Pt pos, pro2::Pt speed, int type)
        : pos_(pos), speed_(speed), speed_base_(speed), type_(static_cast<MushroomType>(type)) {
            last_pos_ = pos;
        }
    
    /**
     * @brief Pinta el bolet a la finestra.
     * @param window Referència a la finestra.
     * @pre La finestra ha d'estar inicialitzada.
     * @post El bolet es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Retorna la posició actual del bolet.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat del bolet.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Estableix una nova coordenada Y per a la posició del bolet.
     * @param y Nou valor per a la coordenada Y.
     * @pre Cap.
     * @post La coordenada Y del bolet s'actualitza.
     */
    void set_y(int y) {
        pos_.y = y;
    }

    /**
     * @brief Estableix si el bolet està a terra.
     * @param grounded Valor booleà.
     * @pre Cap.
     * @post L'estat de grounded del bolet s'actualitza i la velocitat vertical es posa a 0 si grounded és true.
     */
    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    /**
     * @brief Retorna el tipus de bolet.
     * @return Tipus de bolet (Classic o Follower).
     * @pre Cap.
     * @post No modifica l'estat del bolet.
     */
    MushroomType type() const { 
        return type_; 
    }

    /**
     * @brief Actualitza l'estat del bolet (moviment, col·lisions)
     * @param window Referència a la finestra.
     * @param platforms Plataformes del nivell.
     * @param pipes Tubs del nivell.
     * @param mario_pos Posició actual de Mario.
     * @pre La finestra, plataformes i tubs han d'estar inicialitzats.
     * @post L'estat del bolet pot veure's modificat (posició, velocitat, col·lisions).
     */
    void update(pro2::Window& window, const std::set<Platform*>& platforms, const std::set<Pipes*>& pipes, pro2::Pt mario_pos);

    /**
     * @brief Obtè el rectangle que envolta el bolet.
     * @return Rectangle amb les coordenades del bolet.
     * @pre Cap.
     * @post No modifica l'estat del bolet.
     */
    pro2::Rect get_rect() const;

    /**
     * @brief Fa saltar el bolet si està a terra.
     * @pre El bolet ha d'estar a terra.
     * @post El bolet inicia un salt si estava a terra.
     */
    void jump();

 private:
    static const std::vector<std::vector<std::vector<int>>> mushroom_sprite_normal_;
};

#endif