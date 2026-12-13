#pragma once

namespace vr14 {

constexpr int NombrePostes = 4;
constexpr int NombreObjets = 5;

enum Poste { Preparation, Encrage, Sechage, Controle };

struct Point {
    float x, y, z;
};

struct Objet {
    char nom[32];
    Point position;
    Point taille;
};

struct Plan {
    Poste ordre[NombrePostes];
    float dureeSechage;
    Objet objets[NombreObjets];
};

struct Essai {
    int etape = 0;
    int erreurs = 0;
    float secondes = 0;
    float reste = 0;
    Point positions[NombreObjets]{};
};

enum class Resultat { Accepte, MauvaisOrdre, SechageEnCours, Termine };

const char* NomPoste(Poste poste);
bool LirePlan(const char* texte, Plan& plan);
void Commencer(const Plan& plan, Essai& essai);
Resultat Deposer(const Plan& plan, Essai& essai, Poste poste);
bool Avancer(Essai& essai, float dt);
int EcrireEtat(const Plan& plan, const Essai& essai, char* texte, int capacite);
bool LireEtat(const Plan& plan, const char* texte, Essai& essai);

} // namespace vr14
