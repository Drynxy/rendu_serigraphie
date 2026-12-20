#include "piece.h"

namespace vr14 {

Point TranslationVersPoste(Point centreYeux, int poste) {
    Point cible = Entree;
    if (poste >= 0 && poste < NombrePostes) {
        cible = Tables[poste].centre;
        cible.z += 0.80f;
    }
    return {cible.x - centreYeux.x, 0, cible.z - centreYeux.z};
}

// Origine en bas à gauche de chaque mur, axe longitudinal unitaire.
// Centrage des ouvertures provisoire en attendant leurs déports mesurés.
const Mur murs[4] = {
    {{0, 0, 0}, {1, 0, 0}, Longueur, {(Longueur - 1.16f) / 2, 0, 1.16f, 2.10f}},
    {{0, 0, -Largeur}, {1, 0, 0}, Longueur, {}},
    {{0, 0, 0}, {0, 0, -1}, Largeur, {(Largeur - 1.26f) / 2, 0.90f, 1.26f, 1.39f}},
    {{Longueur, 0, 0}, {0, 0, -1}, Largeur, {(Largeur - 0.70f) / 2, 1.10f, 0.70f, 0.50f}}
};

Point PointDuMur(const Mur& mur, float u, float hauteur) {
    return {mur.origine.x + u * mur.direction.x, mur.origine.y + hauteur,
            mur.origine.z + u * mur.direction.z};
}

int SurfacesDuMur(const Mur& mur, Surface (&surfaces)[4]) {
    int compte = 0;
    const auto rectangle = [&](float u0, float y0, float u1, float y1) {
        if (u0 >= u1 || y0 >= y1) return;
        surfaces[compte++] = {{PointDuMur(mur, u0, y0), PointDuMur(mur, u1, y0),
                              PointDuMur(mur, u1, y1), PointDuMur(mur, u0, y1)}};
    };
    const auto& o = mur.ouverture;
    if (o.largeur <= 0) {
        rectangle(0, 0, mur.largeur, Hauteur);
    } else {
        rectangle(0, 0, o.u, Hauteur);
        rectangle(o.u + o.largeur, 0, mur.largeur, Hauteur);
        rectangle(o.u, 0, o.u + o.largeur, o.bas);
        rectangle(o.u, o.bas + o.hauteur, o.u + o.largeur, Hauteur);
    }
    return compte;
}
} // namespace vr14
