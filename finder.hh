/**
 * @file finder.hh
 * @brief Declaració de la classe Finder per a la gestió eficient d'objectes espacials.
 */

#ifndef FINDER_HH
#define FINDER_HH

#include <map>
#include <set>
#include "geometry.hh"

/**
 * @class Finder
 * @brief Classe per gestionar objectes espacials en una quadrícula per consultar-ho amb eficiencia.
 * 
 * Utilitza una quadrícula de cel·les de mida fixa per accelerar les operacions d'afegir, eliminar,
 * actualitzar i consultar objectes que ocupen un rectangle en un espai 2D.
 * 
 * @tparam T Tipus dels objectes emmagatzemats. Es requereix que tinguin un mètode `get_rect()` que retorni un `pro2::Rect`.
 */
template <typename T>
class Finder {
private:
    /// Mapa d’objectes a les cel·les (Pt) que ocupen.
    std::map<T*, std::set<pro2::Pt>> object_point;

    /// Mapa de cel·les (Pt) als objectes que les ocupen.
    std::map<pro2::Pt, std::set<T*>> grid;

    /// Mida de cada cel·la de la quadrícula.
    int cell_size;

    /**
     * @brief Calcula les cel·les que cobreixen un rectangle donat.
     * 
     * @param rect Rectangle a cobrir.
     * @return std::set<pro2::Pt> Conjunt de cel·les (coordenades) que intersequen amb el rectangle.
     */
    std::set<pro2::Pt> get_covered_cells(const pro2::Rect& rect) const {
        std::set<pro2::Pt> cells;
        int left_cell = rect.left - (rect.left % cell_size);
        int right_cell = rect.right - (rect.right % cell_size);
        int top_cell = rect.top - (rect.top % cell_size);
        int bottom_cell = rect.bottom - (rect.bottom % cell_size);

        for (int i = left_cell; i <= right_cell; i += cell_size) {
            for (int j = top_cell; j <= bottom_cell; j += cell_size) {
                cells.insert(pro2::Pt{i, j});
            }
        }
        return cells;
    }

public:

    /**
     * @brief Constructor per defecte. Fa servir una mida de cel·la de 100 unitats.
     * @pre Cap.
     * @post Crea una quadrícula amb cel·les de mida 100.
     */
    Finder() : cell_size(100) {}

    /**
     * @brief Constructor amb mida de cel·la personalitzada.
     * @param n Mida de cel·la a utilitzar.
     * @pre n > 0.
     * @post Crea una quadrícula amb cel·les de mida n.
     */
    Finder(int n) : cell_size(n) {}

    /**
     * @brief Afegeix un objecte a la quadrícula.
     * @param t Punter a l'objecte que es vol afegir.
     * @pre t no pot ser nullptr i ha de tenir un mètode get_rect().
     * @post L'objecte queda afegit a la quadrícula.
     */
    void add(T* t) {
        pro2::Rect rect = t->get_rect();
        std::set<pro2::Pt> cells = get_covered_cells(rect);
        for (const pro2::Pt& cell : cells) {
            grid[cell].insert(t);
            object_point[t].insert(cell);
        }
    }

    /**
     * @brief Elimina un objecte de la quadrícula.
     * @param t Punter a l'objecte que es vol eliminar.
     * @pre t ha d'haver estat afegit prèviament amb add().
     * @post L'objecte queda eliminat de la quadrícula.
     */
    void remove(T* t) {
        auto it = object_point.find(t);
        if (it != object_point.end()) {
            for (const pro2::Pt& cell : it->second) {
                grid[cell].erase(t);
                if (grid[cell].empty()) grid.erase(cell);
            }
            object_point.erase(it);
        }
    }

    /**
     * @brief Actualitza la posició d’un objecte a la quadrícula.
     * @param t Punter a l'objecte que es vol actualitzar.
     * @pre t ha d'haver estat afegit prèviament amb add().
     * @post L'objecte es reubica a la quadrícula segons la seva nova posició.
     */
    void update(T* t) {
        remove(t);
        add(t);
    }

    /**
     * @brief Retorna el conjunt d'objectes amb rectangles 
     *        total o parcialment dins de `rect`.
     * @param rect El rectangle de cerca.
     * @return Un conjunt de punters a objectes que tenen un rectangle parcial o totalment dins de `rect`.
     * @pre rect ha d'estar ben format.
     * @post No modifica l'estat de la quadrícula ni dels objectes.
     */
    std::set<T*> query(const pro2::Rect& rect) const {
        std::set<T*> result;
        std::set<pro2::Pt> cells = get_covered_cells(rect);
        for (const pro2::Pt& cell : cells) {
            auto it = grid.find(cell);
            if (it != grid.end()) {
                for (T* obj : it->second) {
                    const pro2::Rect& r = obj->get_rect();

                    bool intersects = !(r.right < rect.left || r.left > rect.right ||
                                        r.bottom < rect.top || r.top > rect.bottom);

                    if (intersects) {
                        result.insert(obj);
                    }
                }
            }
        }
        return result;
    }
};

#endif // FINDER_HH
