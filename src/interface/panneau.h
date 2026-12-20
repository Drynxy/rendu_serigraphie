#pragma once

#include "../piece/piece.h"

namespace vr14::panneau {
// Face intérieure du mur du fond, au-dessus des étiquettes des postes.
constexpr float Z = -Largeur + 0.04f;
constexpr float Centre = Longueur / 2;
constexpr float DemiLargeur = 1.94f;
constexpr float Bas = 1.59f;
constexpr float Haut = 2.93f;

constexpr Surface Rectangle(float gauche, float bas, float droite, float haut) {
    return {{{gauche, bas, Z}, {droite, bas, Z}, {droite, haut, Z}, {gauche, haut, Z}}};
}

constexpr Surface Fond = Rectangle(Centre - DemiLargeur, Bas, Centre + DemiLargeur, Haut);
constexpr Surface Bandeau = Rectangle(Centre - DemiLargeur, 2.54f, Centre + DemiLargeur, Haut);
constexpr Surface Signal = Rectangle(Centre - DemiLargeur, Bas, Centre - DemiLargeur + 0.055f, Haut);
constexpr Surface Separateur = Rectangle(0.72f, 1.97f, 4.28f, 1.985f);
} // namespace vr14::panneau
