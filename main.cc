/**
 * @file main.cc
 * @mainpage Documentació del joc Mario PRO2
 *
 * @section intro_section Introducció
 *
 * Aquest projecte és un videojoc inspirat en Mario, desenvolupat com a part de l'assignatura de Programació 2 (PRO2).
 * L'objectiu principal és implementar un joc en 2D on el personatge principal, en Mario, interacciona amb
 * diferents elements de l'entorn, com plataformes, tubs (pipes), caixes misterioses, monedes i enemics.
 * 
 * @section features_section Característiques principals
 *
 * - **Moviment de Mario**: Mario pot moure's cap a l'esquerra, la dreta i saltar.
 * - **Interacció amb l'entorn**:
 *   - Mario pot caminar i saltar sobre plataformes i tubs.
 *   - Pot recollir objectes com bolets (mushrooms) per fer-se gran (només el primer bolet clàssic el fa créixer).
 *     Si agafa més bolets clàssics li suma 5 punts. 
 *   - Pot agafar monedes per acumular punts que es mostren a la pantalla.
 *   - Pot interactuar amb caixes misterioses per activar esdeveniments (monedes, bolets clàssics o followers).
 *   - Els bolets followers persegueixen a Mario i li poden fer perdre una vida.
 * - **Càmera dinàmica**: La càmera segueix Mario mentre es mou pel nivell.
 * - **Elements visuals**: Núvols, muntanyes i cors decoren l'entorn. Els cors representen les vides de Mario.
 * - **Sistema de puntuació**: Hi ha un comptador de monedes recollides per Mario.
 * - **Gestió de vides**: Mario perd una vida si cau o si el toca un bolet follower.
 * - **Pantalla de pausa i de Game Over**. 
 *
 * @section structure_section Estructura del projecte
 *
 * El projecte està organitzat en les següents classes principals:
 * - **Game**: Classe principal que gestiona el flux del joc, incloent l’actualització dels objectes, la càmera i el renderitzat.
 * - **Mario**: Representa el personatge principal, incloent el seu moviment, col·lisions i estat (petit/gran).
 * - **Platform**: Defineix les plataformes sobre les quals Mario pot caminar.
 * - **Pipes**: Representa les canonades amb les quals Mario pot interactuar.
 * - **Box**: Representa les caixes misterioses que activen esdeveniments en ser colpejades des de sota.
 * - **Mushroom**: Representa els bolets (clàssic i follower) que Mario pot recollir o que el poden atacar.
 * - **Coin**: Representa les monedes que Mario pot recollir.
 * - **Heart, Cloud, Mountain**: Elements decoratius de l’entorn.
 *
 * @section usage_section Ús
 *
 * - **Controls**:
 *   - Fletxa esquerra: Moure Mario cap a l’esquerra.
 *   - Fletxa dreta: Moure Mario cap a la dreta.
 *   - Fletxa amunt: Saltar.
 *   - Tecla 'P': Pausar o reprendre el joc.
 *   - Tecla 'Escape': Sortir del joc.
 *
 * - **Objectiu**:
 *   - Recull bolets i monedes per augmentar la teva puntuació.
 *   - Interactua amb les caixes misterioses per obtenir recompenses o desafiaments.
 *   - Evita caure fora de les plataformes i sobreviu als bolets followers.
 *
 * Projecte desenvolupat per Linshan Yang com a part de l’assignatura de Programació 2 (PRO2) en la FIB UPC.
 */

#include <vector>
#include "game.hh"
#include "window.hh"

using namespace std;

const int WIDTH = 480, HEIGHT = 320;
const int ZOOM = 2;
const int FPS = 48;

int main() {
    pro2::Window window("Mario Pro 2", WIDTH, HEIGHT, ZOOM);
    window.set_fps(FPS);

    Game game(WIDTH, HEIGHT);

    while (window.next_frame() && !game.is_finished()) {
            game.update(window);
            game.paint(window);
    }
}