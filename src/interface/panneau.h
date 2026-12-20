#pragma once

#include "../piece/piece.h"
#include <cstdio>

namespace vr14::panneau {
// Face intérieure du mur du fond, au-dessus des étiquettes des postes.
constexpr float Z = -Largeur + 0.04f;
constexpr float Centre = Longueur / 2;
constexpr float DemiLargeur = 1.94f;
constexpr float Bas = 1.59f;
constexpr float Haut = 3.14f;

enum class EtatLigne { Validee, Active, Attente };

inline bool APortee(Poste poste, Point tete) {
    const auto centre = Tables[poste].centre;
    const float dx = centre.x - tete.x, dz = centre.z - tete.z;
    return dx * dx + dz * dz <= 1.69f;
}

struct Retour {
    const char* texte = nullptr;
    float reste = 0;
    bool erreur = false;

    void Afficher(const char* message, bool refus = false) {
        texte = message;
        erreur = refus;
        reste = refus ? 3.0f : 1.5f;
    }

    void Actualiser(float dt) {
        reste -= dt;
        if (reste <= 0) *this = {};
    }
};

inline void Guider(const Plan& plan, const Essai& essai, Point tete, int selection,
                   int tenu, char (&texte)[96]) {
    if (essai.reste > 0) {
        std::snprintf(texte, sizeof(texte), "Sechage : attendez %.1f s", double(essai.reste));
    } else if (essai.etape == NombrePostes) {
        std::snprintf(texte, sizeof(texte), "Bravo ! 4/4 | F10 : recommencer");
    } else if (tenu > 0) {
        std::snprintf(texte, sizeof(texte), "E : poser l'objet puis 1 : tee-shirt");
    } else if (tenu == 0) {
        const Poste poste = plan.ordre[essai.etape];
        if (APortee(poste, tete))
            std::snprintf(texte, sizeof(texte), "F%d : valider %s", 1 + poste, NomPoste(poste));
        else
            std::snprintf(texte, sizeof(texte), "%d : rejoindre %s", 6 + poste, NomPoste(poste));
    } else if (selection != 0) {
        std::snprintf(texte, sizeof(texte), "1 : choisir le tee-shirt");
    } else if (EvaluerPrise(essai, 0, tete) == Prise::Possible) {
        std::snprintf(texte, sizeof(texte), "E : saisir le tee-shirt");
    } else {
        std::snprintf(texte, sizeof(texte), "Approchez-vous du tee-shirt");
    }
}

struct Progression {
    int validees;
    EtatLigne lignes[NombrePostes];
};

inline Progression LireProgression(const Essai& essai) {
    // Deposer avance dès le début du séchage, avant la fin du minuteur.
    Progression p{};
    p.validees = essai.etape - (essai.reste > 0 ? 1 : 0);
    for (int i = 0; i < NombrePostes; ++i)
        p.lignes[i] = i < p.validees ? EtatLigne::Validee :
                      i == p.validees ? EtatLigne::Active : EtatLigne::Attente;
    return p;
}

constexpr Surface Rectangle(float gauche, float bas, float droite, float haut) {
    return {{{gauche, bas, Z}, {droite, bas, Z}, {droite, haut, Z}, {gauche, haut, Z}}};
}

constexpr Surface Fond = Rectangle(Centre - DemiLargeur, Bas, Centre + DemiLargeur, Haut);
constexpr Surface Bandeau = Rectangle(Centre - DemiLargeur, 2.86f, Centre + DemiLargeur, Haut);
constexpr Surface Signal = Rectangle(Centre - DemiLargeur, Bas, Centre - DemiLargeur + 0.055f, Haut);
constexpr Surface Separateur = Rectangle(0.72f, 1.84f, 4.28f, 1.855f);
} // namespace vr14::panneau
