#ifndef METER_H
#define METER_H

// Mètre virtuel : règle d'un mètre posée dans la scène pour vérification des cotes.
// Échelle 1 : 1 mètre dans la scène = 1 mètre dans la vraie pièce.
// Tolérance de vérification : +/- 2 cm.

namespace nk {

class Meter {
public:
    // Longueur du mètre en mètres (échelle 1 = 1 mètre réel)
    static constexpr float length_m = 1.0f;

    // Dessine le mètre virtuel à la position donnée (en mètres, échelle 1)
    // La règle est orientée le long de l'axe X par défaut.
    static void draw(float x, float y, float z);

    // Vérifie qu'une cote mesurée dans la scène correspond à la cote réelle
    // Retourne true si l'écart est <= 2 cm (0.02 m)
    static bool verify(float measured_m, float real_m, float tolerance_m = 0.02f);
};

} // namespace nk

#endif // METER_H
