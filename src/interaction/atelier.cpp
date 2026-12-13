#include "atelier.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace vr14 {
namespace {
const char* const noms[] = {"PREPARATION", "ENCRAGE", "SECHAGE", "CONTROLE"};

int CodePoste(const char* nom) {
    for (int i = 0; i < NombrePostes; ++i) {
        if (std::strcmp(nom, noms[i]) == 0) return i;
    }
    return -1;
}

bool PositionValide(Point p) {
    return p.x >= 0 && p.x <= 5 && p.y >= 0 && p.y <= 3.2f && p.z >= -4 && p.z <= 0;
}

bool TailleValide(Point p) {
    return p.x > 0 && p.x <= 2 && p.y > 0 && p.y <= 2 && p.z > 0 && p.z <= 2;
}
bool LireObjet(const char* texte, Objet& objet) {
    int avance = 0;
    if (std::sscanf(texte, "VR14-OBJET-1 %31s %f %f %f %2d %n", objet.nom,
                    &objet.position.x, &objet.position.y, &objet.position.z,
                    &objet.nombreVolumes, &avance) != 5 || avance == 0 ||
        !PositionValide(objet.position) || objet.nombreVolumes < 1 || objet.nombreVolumes > MaxVolumes) return false;
    texte += avance;
    for (int i = 0; i < objet.nombreVolumes; ++i) {
        auto& volume = objet.volumes[i];
        avance = 0;
        if (std::sscanf(texte, " %f %f %f %f %f %f %n", &volume.centre.x, &volume.centre.y, &volume.centre.z,
                        &volume.taille.x, &volume.taille.y, &volume.taille.z, &avance) != 6 || avance == 0 ||
            !TailleValide(volume.taille) || !(std::fabs(volume.centre.x) <= 1 &&
            std::fabs(volume.centre.y) <= 1 && std::fabs(volume.centre.z) <= 1)) return false;
        texte += avance;
    }
    return *texte == '\0';
}
}

const Support Tables[NombrePostes] = {
    {{0.7f, 0.45f, -3.45f}, {0.95f, 0.80f, 0.65f}},
    {{1.9f, 0.45f, -3.45f}, {0.95f, 0.80f, 0.65f}},
    {{3.1f, 0.45f, -3.45f}, {0.95f, 0.80f, 0.65f}},
    {{4.3f, 0.45f, -3.45f}, {0.95f, 0.80f, 0.65f}}
};

Prise EvaluerPrise(const Essai& essai, int index, Point tete) {
    if (index < 0 || index >= NombreObjets) return Prise::HorsPortee;
    if (index == 0 && essai.reste > 0) return Prise::Sechage;
    const auto p = essai.positions[index];
    const float dx = p.x - tete.x, dz = p.z - tete.z;
    return dx * dx + dz * dz <= 1.44f ? Prise::Possible : Prise::HorsPortee;
}

bool PoserObjet(const Plan& plan, Essai& essai, int index, Point cible) {
    if (index < 0 || index >= NombreObjets || !std::isfinite(cible.x) || !std::isfinite(cible.z)) return false;
    const auto& objet = plan.objets[index];
    if (objet.nombreVolumes < 1 || objet.nombreVolumes > MaxVolumes) return false;
    auto bord = [](const Volume& v, float sens) {
        return Point{v.centre.x + sens * v.taille.x / 2, v.centre.y + sens * v.taille.y / 2,
                     v.centre.z + sens * v.taille.z / 2};
    };
    auto min = bord(objet.volumes[0], -1), max = bord(objet.volumes[0], 1);
    for (int i = 1; i < objet.nombreVolumes; ++i) {
        const auto bas = bord(objet.volumes[i], -1), haut = bord(objet.volumes[i], 1);
        min = {std::min(min.x, bas.x), std::min(min.y, bas.y), std::min(min.z, bas.z)};
        max = {std::max(max.x, haut.x), std::max(max.y, haut.y), std::max(max.z, haut.z)};
    }
    if (cible.x + min.x < 0 || cible.x + max.x > 5 || cible.z + min.z < -4 || cible.z + max.z > 0) return false;
    float support = 0;
    for (const auto& table : Tables) {
        const float x0 = table.centre.x - table.taille.x / 2, x1 = table.centre.x + table.taille.x / 2;
        const float z0 = table.centre.z - table.taille.z / 2, z1 = table.centre.z + table.taille.z / 2;
        const float gauche = cible.x + min.x, droite = cible.x + max.x;
        const float avant = cible.z + min.z, arriere = cible.z + max.z;
        if (droite <= x0 || gauche >= x1 || arriere <= z0 || avant >= z1) continue;
        if (gauche < x0 || droite > x1 || avant < z0 || arriere > z1) return false;
        support = table.centre.y + table.taille.y / 2;
    }
    essai.positions[index] = {cible.x, support - min.y, cible.z};
    return true;
}

const char* NomPoste(Poste poste) {
    return noms[poste];
}

bool LirePlan(const char* texte, Plan& plan, LecteurFichier lire, char (&fichierEnErreur)[64]) {
    fichierEnErreur[0] = '\0';
    Plan lu{};
    char nomsLus[NombrePostes][32]{};
    int avance = 0;
    if (std::sscanf(texte, "VR14-PLAN-2 %31s %31s %31s %31s %f %n",
                    nomsLus[0], nomsLus[1], nomsLus[2], nomsLus[3], &lu.dureeSechage, &avance) != 5 ||
        avance == 0 || !(lu.dureeSechage >= 1 && lu.dureeSechage <= 1800)) return false;
    texte += avance;
    unsigned vus = 0;
    for (int i = 0; i < NombrePostes; ++i) {
        const int code = CodePoste(nomsLus[i]);
        if (code < 0 || (vus & (1u << code))) return false;
        vus |= 1u << code;
        lu.ordre[i] = static_cast<Poste>(code);
    }
    if (lu.ordre[NombrePostes - 1] == Sechage) return false;
    for (int i = 0; i < NombreObjets; ++i) {
        char id[32]{};
        avance = 0;
        if (std::sscanf(texte, " %31[a-z0-9-] %n", id, &avance) != 1 || avance == 0) return false;
        texte += avance;
        std::snprintf(fichierEnErreur, sizeof(fichierEnErreur), "data/objets/%s.objet", id);
        char modele[2048]{};
        auto& objet = lu.objets[i];
        if (!lire(fichierEnErreur, modele, sizeof(modele)) || !LireObjet(modele, objet)) return false;
        if (i == 0 && std::strcmp(objet.nom, "TEE-SHIRT") != 0) return false;
        for (int j = 0; j < i; ++j) {
            if (std::strcmp(lu.objets[j].nom, objet.nom) == 0) return false;
        }
    }
    fichierEnErreur[0] = '\0';
    if (*texte) return false;
    plan = lu;
    return true;
}

void Commencer(const Plan& plan, Essai& essai) {
    essai = {};
    for (int i = 0; i < NombreObjets; ++i) essai.positions[i] = plan.objets[i].position;
}

Resultat Deposer(const Plan& plan, Essai& essai, Poste poste) {
    if (essai.etape == NombrePostes) return Resultat::Termine;
    if (essai.reste > 0) return Resultat::SechageEnCours;
    if (plan.ordre[essai.etape] != poste) {
        if (essai.erreurs < 1000000) ++essai.erreurs;
        return Resultat::MauvaisOrdre;
    }
    if (poste == Sechage) essai.reste = plan.dureeSechage;
    ++essai.etape;
    return essai.etape == NombrePostes ? Resultat::Termine : Resultat::Accepte;
}

bool Avancer(Essai& essai, float dt) {
    if (!(dt > 0) || !std::isfinite(dt)) return false;
    if (essai.etape < NombrePostes) essai.secondes += dt;
    if (essai.reste <= 0) return false;
    essai.reste -= dt;
    if (essai.reste > 0) return false;
    essai.reste = 0;
    return true;
}

int EcrireEtat(const Plan& plan, const Essai& essai, char* texte, int capacite) {
    if (capacite <= 0) return -1;
    int utilise = std::snprintf(texte, capacite, "VR14-ETAT-1 %d %d %d %d %.9g %d %d %.9g %.9g\n",
                               plan.ordre[0], plan.ordre[1], plan.ordre[2], plan.ordre[3], plan.dureeSechage,
                               essai.etape, essai.erreurs, essai.secondes, essai.reste);
    if (utilise < 0 || utilise >= capacite) return -1;
    for (int i = 0; i < NombreObjets; ++i) {
        const auto p = essai.positions[i];
        const int ecrit = std::snprintf(texte + utilise, capacite - utilise, "%s %.9g %.9g %.9g\n",
                                        plan.objets[i].nom, p.x, p.y, p.z);
        if (ecrit < 0 || ecrit >= capacite - utilise) return -1;
        utilise += ecrit;
    }
    return utilise;
}

bool LireEtat(const Plan& plan, const char* texte, Essai& essai) {
    Essai lu{};
    int ordre[NombrePostes]{};
    float duree = 0;
    int avance = 0;
    if (std::sscanf(texte, "VR14-ETAT-1 %2d %2d %2d %2d %f %3d %8d %f %f %n",
                    &ordre[0], &ordre[1], &ordre[2], &ordre[3], &duree,
                    &lu.etape, &lu.erreurs, &lu.secondes, &lu.reste, &avance) != 9 || avance == 0 ||
        lu.etape < 0 || lu.etape > NombrePostes || lu.erreurs < 0 || lu.erreurs > 1000000 ||
        !(lu.secondes >= 0) || !std::isfinite(lu.secondes) ||
        !(lu.reste >= 0 && lu.reste <= plan.dureeSechage) || duree != plan.dureeSechage) return false;
    for (int i = 0; i < NombrePostes; ++i) if (ordre[i] != plan.ordre[i]) return false;
    if (lu.reste > 0 && (lu.etape == 0 || plan.ordre[lu.etape - 1] != Sechage)) return false;
    texte += avance;
    for (int i = 0; i < NombreObjets; ++i) {
        auto& p = lu.positions[i];
        char nom[32]{};
        avance = 0;
        if (std::sscanf(texte, " %31s %f %f %f %n", nom, &p.x, &p.y, &p.z, &avance) != 4 ||
            avance == 0 || !PositionValide(p) || std::strcmp(nom, plan.objets[i].nom) != 0) return false;
        texte += avance;
    }
    if (*texte) return false;
    essai = lu;
    return true;
}
} // namespace vr14
