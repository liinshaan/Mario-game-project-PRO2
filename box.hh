#ifndef BOX_HH
#define BOX_HH

#include <iostream>
#include "window.hh"
#include <vector>

/**
 * @enum BoxType
 * @brief Tipus de caixa (Box) del joc.
 */
enum class BoxType {
    Mushroom,   
    Coin,       
    Follower    
};

/**
 * @class Box
 * @file box.hh
 * @brief Classe que representa una caixa (Box) del joc.
 *
 * Una caixa pot ser colpejada per Mario des de sota per activar un esdeveniment (moneda, bolet, etc.).
 * També pot servir com a plataforma per Mario.
 * Inclou animació quan és colpejada des de sota.
 */
class Box {
 private:
    pro2::Pt pos_;                
    BoxType type_;                
    bool hit_ = false;            

    bool animating_ = false;      
    int animation_tick_ = 0;      
    int animation_duration_ = 16; 
    int animation_height_ = 10;  

    static const std::vector<std::vector<std::vector<int>>> boxes_sprite_normal_; 

 public:
    /**
     * @brief Constructor de la caixa.
     * @param pos Posició inicial.
     * @param type Tipus de caixa.
     * @pre Cap.
     * @post La caixa queda inicialitzada a la posició i tipus indicats.
     */
    Box(pro2::Pt pos, BoxType type)
        : pos_(pos), type_(type) {}

    /**
     * @brief Retorna el tipus de caixa.
     * @return Tipus de la caixa (BoxType).
     * @pre Cap.
     * @post No modifica l'estat de la caixa.
     */
    BoxType type() const {
        return type_;
    }

    /**
     * @brief Retorna la posició actual de la caixa.
     * @return Punt amb la posició central de la caixa.
     * @pre Cap.
     * @post No modifica l'estat de la caixa.
     */
    pro2::Pt pos() const {
        return pos_;
    }

    /**
     * @brief Pinta la caixa a la finestra.
     * @param window Referència a la finestra.
     * @param num Índex del sprite a utilitzar.
     * @pre La finestra ha d'estar inicialitzada.
     * @post La caixa es dibuixa a la finestra.
     */
    void paint_box(pro2::Window& window, int num) const;

    /**
     * @brief Retorna el rectangle que ocupa la caixa.
     * @return Rectangle amb les coordenades de la caixa.
     * @pre Cap.
     * @post No modifica l'estat de la caixa.
     */
    pro2::Rect get_rect() const;

    /**
     * @brief Activa la caixa (marca com a tocada).
     * @pre Cap.
     * @post La caixa queda marcada com a tocada.
     */
    void activate() {
        hit_ = true;
    }

    /**
     * @brief Marca la caixa com a tocada.
     * @param v Valor booleà (per defecte true).
     * @pre Cap.
     * @post L'estat de tocada de la caixa s'actualitza segons v.
     */
    void set_touched(bool v = true) {
        hit_ = v;
    }

    /**
     * @brief Indica si la caixa ha estat tocada.
     * @return true si ha estat tocada, false altrament.
     * @pre Cap.
     * @post No modifica l'estat de la caixa.
     */
    bool touched() const {
        return hit_;
    }

    /**
     * @brief Comprova si Mario està col·lisionant amb la caixa des de sota.
     * @param mario Rectangle de Mario.
     * @param vel_y Velocitat vertical de Mario.
     * @return true si Mario colpeja la caixa des de sota.
     * @pre El rectangle de Mario ha d'estar ben format.
     * @post No modifica l'estat de la caixa.
     */
    bool is_touching_from_below(const pro2::Rect& mario, int vel_y) const;

    /**
     * @brief Inicia l'animació de la caixa quan és colpejada des de sota.
     * @pre La caixa no ha d'estar ja animant-se.
     * @post L'animació de la caixa comença.
     */
    void start_animation();

    /**
     * @brief Actualitza la animació de la caixa (cridar cada frame).
     * @pre Si la caixa està animant-se, incrementa el tick d'animació.
     * @post Actualitza l'estat de l'animació de la caixa.
     */
    void update_animation();

    /**
     * @brief Retorna el desplaçament vertical actual de la caixa per l'animació.
     * @return Enter amb el desplaçament en píxels (pot ser negatiu).
     * @pre Cap.
     * @post No modifica l'estat de la caixa.
     */
    int animation_offset() const;

    /**
     * @brief Comprova si un objecte ha travessat la box de dalt a baix.
     * @param plast Posició anterior de l'objecte.
     * @param pcurr Posició actual de l'objecte.
     * @return true si ha travessat la box, false altrament.
     * @pre Les posicions han de ser vàlides.
     * @post No modifica l'estat de la box.
     */
    bool has_crossed_floor_downwards(pro2::Pt plast, pro2::Pt pcurr) const;
};

#endif
