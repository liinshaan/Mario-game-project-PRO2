#ifndef GAME_HH
#define GAME_HH

#include <vector>
#include <list>
#include <functional>
#include "mario.hh"
#include "platform.hh"
#include "window.hh"
#include "utils.hh"
#include "mushroom.hh"
#include "heart.hh"
#include "cloud.hh"
#include "mountain.hh"
#include "pipes.hh"
#include "text_render.hh"
#include "box.hh"
#include "finder.hh"
#include "coin.hh"
#include "words.hh"

/**
 * @class Game
 * @file game.hh
 * @brief Classe principal del joc, gestiona tots els objectes i la lògica principal.
 *
 * Aquesta classe s'encarrega de la gestió de tots els elements del joc: Mario, plataformes,
 * tubs, muntanyes, núvols, caixes, bolets, monedes i cors (vides). També controla la càmera,
 * la puntuació, la pausa, el Game Over i la repetició del mapa.
 */
class Game {
private:
    // Objecte principal del jugador (Mario)
    Mario                 mario_;
    // Llista de cors (vides de Mario)
    std::list<Heart>      heart_;
    // Núvols decoratius
    std::vector<Cloud>    cloud_;
    // Plataformes del mapa
    std::vector<Platform> platforms_;
    // Muntanyes decoratives
    std::vector<Mountain> mountain_;
    // Llista de bolets (mushrooms) actius
    std::list<Mushroom>   mushroom_;
    // Tubs (pipes) del mapa
    std::vector<Pipes>    pipes_;
    // Caixes misterioses i de monedes
    std::vector<Box>      box_;
    // Llista de monedes actives
    std::list<Coin>       coin_;

    // Estructures per optimitzar la cerca d'objectes dins la càmera
    Finder<Platform> platform_finder_;   // Per trobar ràpidament plataformes visibles
    Finder<Pipes>    pipes_finder_;      // Per trobar ràpidament tubs visibles
    Finder<Mushroom> mushroom_finder_;   // Per trobar ràpidament bolets visibles
    Finder<Coin>     coin_finder_;       // Per trobar ràpidament monedes visibles
    Finder<Cloud>    cloud_finder_;      // Per trobar ràpidament núvols visibles
    Finder<Mountain> mountain_finder_;   // Per trobar ràpidament muntanyes visibles
    Finder<Box>      box_finder_;        // Per trobar ràpidament caixes visibles

    // Comptador de monedes recollides per Mario
    int counter;
    // Booleà que indica si el joc ha acabat
    bool finished_;
    // Booleà que indica si el joc està en pausa
    bool paused_;
    // Booleà que indica si Mario s'ha quedat sense vides
    bool no_lives;

    /**
     * @brief Processa les tecles premudes per l'usuari (pausa, sortir, etc.).
     * @param window Referència a la finestra del joc.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Pot modificar l'estat de pausa o finalització del joc.
     */
    void process_keys(pro2::Window& window);

    /**
     * @brief Actualitza tots els objectes del joc (física, col·lisions, etc.).
     * @param window Referència a la finestra del joc.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Pot modificar l'estat dels objectes del joc.
     */
    void update_objects(pro2::Window& window);

    /**
     * @brief Actualitza la posició de la càmera segons la posició de Mario.
     * @param window Referència a la finestra del joc.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Pot modificar la posició de la càmera.
     */
    void update_camera(pro2::Window& window);

    /**
     * @brief Afegeix plataformes amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Les plataformes s'afegeixen a la llista de plataformes.
     */
    void add_platforms(int offset_x);

    /**
     * @brief Afegeix núvols amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Els núvols s'afegeixen a la llista de núvols i al finder.
     */
    void add_clouds(int offset_x);

    /**
     * @brief Afegeix caixes amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Les caixes s'afegeixen a la llista de caixes.
     */
    void add_boxes(int offset_x);

    /**
     * @brief Afegeix tubs amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Els tubs s'afegeixen a la llista de tubs.
     */
    void add_pipes(int offset_x);

    /**
     * @brief Afegeix muntanyes amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Les muntanyes s'afegeixen a la llista de muntanyes.
     */
    void add_mountains(int offset_x);

    /**
     * @brief Afegeix monedes amb desplaçament X.
     * @param offset_x Desplaçament horitzontal per a la secció.
     * @pre Cap.
     * @post Les monedes s'afegeixen a la llista de monedes.
     */
    void add_coins(int offset_x);

    /**
     * @brief Afegeix tots els objectes als seus finders per optimitzar la cerca dins la càmera.
     * @pre Les llistes d'objectes han d'estar inicialitzades.
     * @post Els objectes s'afegeixen als seus finders.
     */
    void add_objects_finder();

    /**
     * @brief Obre una caixa i genera la recompensa corresponent.
     * @param b Referència a la caixa a obrir.
     * @pre La caixa ha d'estar inicialitzada.
     * @post Pot afegir bolets o monedes segons el tipus de caixa.
     */
    void open_box(Box &b);

    /**
     * @brief Actualitza caixes properes (animació i activació).
     * @param window Referència a la finestra del joc.
     * @param nearby_boxes Conjunt de caixes properes.
     * @pre La finestra i les caixes han d'estar inicialitzades.
     * @post Pot modificar l'estat de les caixes i generar recompenses.
     */
    void update_boxes(pro2::Window &window, std::set<Box*>& nearby_boxes);

    /**
     * @brief Actualitza monedes properes (moviment, col·lisions).
     * @param window Referència a la finestra del joc.
     * @param nearby_coin Conjunt de monedes properes.
     * @param nearby_pipes Conjunt de tubs propers.
     * @param nearby_platforms Conjunt de plataformes properes.
     * @pre La finestra i els conjunts han d'estar inicialitzats.
     * @post Pot modificar l'estat de les monedes i la puntuació.
     */
    void update_coins(pro2::Window &window, std::set<Coin *> &nearby_coin, std::set<Pipes *> &nearby_pipes, std::set<Platform *> &nearby_platforms);

    /**
     * @brief Actualitza bolets propers (moviment, col·lisions).
     * @param window Referència a la finestra del joc.
     * @param nearby_mushroom Conjunt de bolets propers.
     * @param nearby_pipes Conjunt de tubs propers.
     * @param nearby_platforms Conjunt de plataformes properes.
     * @pre La finestra i els conjunts han d'estar inicialitzats.
     * @post Pot modificar l'estat dels bolets, de Mario i de les vides.
     */
    void update_mushrooms(pro2::Window &window, std::set<Mushroom *> &nearby_mushroom, std::set<Pipes *> &nearby_pipes, std::set<Platform *> &nearby_platforms);

    /// Color de fons del cel
    static constexpr int sky_blue = 0x5c94fc;

    // Vectors base per generar el mapa repetit (plataformes, muntanyes, núvols, tubs, caixes i monedes)
    static const std::vector<Platform> base_platforms;
    static const std::vector<Mountain> base_mountains;
    static const std::vector<Cloud> base_clouds;
    static const std::vector<Pipes> base_pipes;
    static const std::vector<Box> base_boxes;
    static const std::vector<Coin> base_coins;

public:
    /**
     * @brief Constructor principal del joc.
     * @param width Amplada de la finestra.
     * @param height Alçada de la finestra.
     * @pre Cap.
     * @post El joc queda inicialitzat amb la mida de finestra indicada.
     */
    Game(int width, int height);

    /**
     * @brief Actualitza l'estat del joc (crida a update_objects i update_camera).
     * @param window Referència a la finestra del joc.
     * @pre La finestra ha d'estar inicialitzada.
     * @post L'estat del joc i dels objectes es pot veure modificat.
     */
    void update(pro2::Window& window);

    /**
     * @brief Pinta tots els objectes del joc a la finestra.
     * @param window Referència a la finestra del joc.
     * @pre La finestra ha d'estar inicialitzada.
     * @post Els objectes del joc es dibuixen a la finestra.
     */
    void paint(pro2::Window& window);

    /**
     * @brief Retorna si el joc ha acabat.
     * @return true si el joc ha acabat, false altrament.
     * @pre Cap.
     * @post No modifica l'estat del joc.
     */
    bool is_finished() const {
        return finished_;
    }

    /**
     * @brief Retorna si el joc està en pausa.
     * @return true si el joc està en pausa, false altrament.
     * @pre Cap.
     * @post No modifica l'estat del joc.
     */
    bool is_paused() const {
        return paused_;
    }
};

#endif