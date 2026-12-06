#ifndef PIECE_H
#define PIECE_H

namespace nk {

// Cotes de la pièce (mesures réelles en mètres, issues de docs/PIECE.md)
struct PieceCotes {
    static constexpr float sol_longueur_m  = 5.00f;  // 500 cm
    static constexpr float sol_largeur_m   = 4.00f;  // 400 cm
    static constexpr float plafond_hauteur_m = 3.20f; // 320 cm
    static constexpr float porte_largeur_m   = 1.16f; // 116 cm
    static constexpr float porte_hauteur_m   = 2.10f; // 210 cm
    static constexpr float fenetre1_largeur_m = 1.26f; // 126 cm
    static constexpr float fenetre1_hauteur_m = 1.39f; // 139 cm
    static constexpr float fenetre2_largeur_m = 0.70f; // 70 cm
    static constexpr float fenetre2_hauteur_m = 0.50f; // 50 cm
};


void draw_piece_vide();

}

#endif
