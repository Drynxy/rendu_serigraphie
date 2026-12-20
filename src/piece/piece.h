#pragma once

#include "../interaction/atelier.h"

namespace vr14 {

constexpr float Longueur = 5.00f;
constexpr float Largeur = 4.00f;
constexpr float Hauteur = 3.20f;
constexpr Point Entree{2.5f, 1.65f, -0.3f};
Point TranslationVersPoste(Point centreYeux, int poste);

struct Ouverture { float u, bas, largeur, hauteur; };
struct Mur { Point origine, direction; float largeur; Ouverture ouverture; };
struct Surface { Point coins[4]; };

extern const Mur murs[4];
Point PointDuMur(const Mur& mur, float u, float hauteur);
int SurfacesDuMur(const Mur& mur, Surface (&surfaces)[4]);

} // namespace vr14
