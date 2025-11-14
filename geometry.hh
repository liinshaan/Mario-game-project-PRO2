/**
 * @file geometry.hh
 * @brief Estructures bàsiques de geometria: punts i rectangles.
 */

#ifndef GEOMETRY_HH
#define GEOMETRY_HH

namespace pro2 {

/**
 * @brief Representa un punt al pla.
 */
struct Pt {
    int x = 0; 
    int y = 0; 
};

/**
 * @brief Compara dos punts del pla
 * 
 * La comparació és necessària per poder fer servir `Pt` com a clau d'un `map`.
 * La comparació utilitza primer la coordenada `x` (com si fos més "important"), 
 * i, quan les `x`s són iguals, la coordenada `y`.
 * @pre Cap.
 * @post No modifica l'estat dels punts.
 */
inline bool operator<(const Pt& a, const Pt& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

/**
 * @brief Representa un rectangle al pla.
 *
 * Les coordenades són: left (esquerra), top (dalt), right (dreta), bottom (baix).
 */
struct Rect {
    int left;   
    int top;    
    int right;
    int bottom; 
};

}

#endif