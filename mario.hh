/**
 * @file mario.hh
 * @brief Declaració de la classe Mario per al personatge principal del joc.
 */

#ifndef MARIO_HH
#define MARIO_HH

#include <iostream>
#include <vector>
#include <list>
#include <set>
#include "platform.hh"
#include "window.hh"
#include "pipes.hh"
#include "mushroom.hh"
#include "box.hh"

/**
 * @class Mario
 * @brief Classe que representa el personatge principal, Mario.
 */
class Mario {
 private:
    pro2::Pt pos_, last_pos_;
    pro2::Pt speed_ = {0, 0};
    pro2::Pt accel_ = {0, 0};
    int accel_time_ = 0;
    double scale;
    int width, height;
    int key_jump_, key_right_, key_left_;
    bool grounded_ = false;
    bool looking_left_ = false;
    bool fell_last_frame_ = false;
    bool grown = false;

    // Atributs per la posició segura de Mario 
    pro2::Pt last_safe_pos_;
    int frames_since_safe_ = 0;

    /**
     * @brief Aplica la física bàsica a Mario (gravetat, acceleració, moviment).
     * @pre Cap.
     * @post Actualitza la posició i velocitat de Mario segons la física.
     */
    void apply_physics_();

    /// Sprite de Mario en estat normal
    static const std::vector<std::vector<int>> mario_sprite_normal_;

    /**
     * @brief Actualitza col·lisions amb tubs.
     * @param window Referència a la finestra.
     * @param pipes Conjunt de tubs del nivell.
     * @pre La finestra i el conjunt de tubs han d'estar inicialitzats.
     * @post Pot modificar la posició i estat de Mario segons col·lisions amb tubs.
     */
    void update_pipes(pro2::Window& window, const std::set<Pipes*>& pipes);

    /**
     * @brief Actualitza col·lisions amb plataformes.
     * @param window Referència a la finestra.
     * @param platform Conjunt de plataformes del nivell.
     * @pre La finestra i el conjunt de plataformes han d'estar inicialitzats.
     * @post Pot modificar la posició i estat de Mario segons col·lisions amb plataformes.
     */
    void update_platforms(pro2::Window& window, const std::set<Platform*>& platform);

    /**
     * @brief Actualitza col·lisions amb caixes.
     * @param window Referència a la finestra.
     * @param boxes Conjunt de caixes del nivell.
     * @pre La finestra i el conjunt de caixes han d'estar inicialitzats.
     * @post Pot modificar la posició i estat de Mario segons col·lisions amb caixes.
     */
    void update_boxes(pro2::Window& window, const std::set<Box*>& boxes);

 public:
    /**
     * @brief Constructor de Mario.
     * @param pos Posició inicial.
     * @param kleft Tecla per moure a l'esquerra.
     * @param kright Tecla per moure a la dreta.
     * @param kjump Tecla per saltar.
     * @pre Cap.
     * @post Mario queda inicialitzat a la posició i amb les tecles indicades.
     */
    Mario(pro2::Pt pos, int kleft, int kright, int kjump)
        : pos_(pos), last_pos_(pos),
          key_left_(kleft), key_right_(kright), key_jump_(kjump), scale(1),
          last_safe_pos_(pos) 
    {
        width = mario_sprite_normal_[0].size();
        height = mario_sprite_normal_.size();
    }

    /**
     * @brief Pinta Mario a la finestra.
     * @param window Referència a la finestra.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Mario es dibuixa a la finestra.
     */
    void paint(pro2::Window& window) const;

    /**
     * @brief Indica si Mario ha caigut fora de la pantalla.
     * @return true si Mario ha caigut, false altrament.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    bool has_fallen() const {
        return pos_.y > 600;
    }

    /**
     * @brief Indica si Mario ha caigut en aquest frame.
     * @return true només el frame en què cau.
     * @pre Cap.
     * @post Actualitza l'estat intern de caiguda de Mario.
     */
    bool fell_this_frame() {
        bool fell_now = has_fallen();
        bool just_fell = fell_now && !fell_last_frame_;
        fell_last_frame_ = fell_now;
        return just_fell;
    }

    /**
     * @brief Retorna la posició actual de Mario.
     * @return Punt amb la posició.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Estableix un nou factor d'escala i ajusta les dimensions.
     * @pre Cap.
     * @post Mario canvia de mida (petit/gran).
     */
    void change_size();

    /**
     * @brief Indica si Mario està en estat gran.
     * @return true si està gran, false si està petit.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    bool is_grown(){
        return grown;
    }

    /**
     * @brief Estableix una nova coordenada Y per a la posició de Mario.
     * @param y Nou valor per a la coordenada Y.
     * @pre Cap.
     * @post La coordenada Y de Mario s'actualitza.
     */
    void set_y(int y) {
        pos_.y = y;
    }

    /**
     * @brief Indica si Mario està a terra.
     * @return true si està a terra, false altrament.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    bool is_grounded() const {
        return grounded_;
    }

    /**
     * @brief Estableix si Mario està a terra.
     * @param grounded Valor booleà.
     * @pre Cap.
     * @post L'estat de grounded de Mario s'actualitza i la velocitat vertical es posa a 0 si grounded és true.
     */
    void set_grounded(bool grounded) {
        grounded_ = grounded;
        if (grounded_) {
            speed_.y = 0;
        }
    }

    /**
     * @brief Fa saltar Mario si està a terra.
     * @pre Mario ha d'estar a terra.
     * @post Mario inicia un salt si estava a terra.
     */
    void jump();
    
    /**
     * @brief Actualitza l'estat de Mario segons les tecles premudes i les col·lisions.
     * @param window Referència a la finestra.
     * @param platform Plataformes del nivell.
     * @param pipes Tubs del nivell.
     * @param boxes Caixes del nivell.
     * @pre La finestra, plataformes, tubs i caixes han d'estar inicialitzats.
     * @post L'estat de Mario pot veure's modificat (posició, velocitat, col·lisions).
     */
    void update(pro2::Window &window, const std::set<Platform *> &platform, const std::set<Pipes *> &pipes, const std::set<Box *> &boxes);

    /**
     * @brief Obtè el rectangle que envolta el Mario.
     * @return Retorna un objecte "Rect" que representa el rectangle que envolta Mario,
     *         amb les coordenades (left, top, right, bottom) que defineixen els límits del rectangle.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    pro2::Rect get_rect();

    /**
     * @brief Retorna la velocitat actual de Mario.
     * @return Punt amb la velocitat.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    const pro2::Pt speed() const { 
        return speed_; 
    }

    /**
     * @brief Actualitza la posició segura de Mario (per tornar-hi si cau).
     * @pre Cap.
     * @post Pot actualitzar la darrera posició segura de Mario.
     */
    void update_safe_position();

    /**
     * @brief Retorna la darrera posició segura de Mario.
     * @return Punt amb la posició segura.
     * @pre Cap.
     * @post No modifica l'estat de Mario.
     */
    void last_safe_pos() { 
        pos_ = last_safe_pos_; 
    }

 private:
};

#endif