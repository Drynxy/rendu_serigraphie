#pragma once

namespace vr14 {

constexpr int NombrePostes = 4;
constexpr int NombreObjets = 5;

enum Poste { Preparation, Encrage, Sechage, Controle };

struct Point {
    float x, y, z;
};

constexpr int MaxVolumes = 8;

struct Volume {
    Point centre;
    Point taille;
};

struct Objet {
    char nom[32];
    Point position;
    int nombreVolumes;
    Volume volumes[MaxVolumes];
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

struct Support {
    Point centre;
    Point taille;
};

enum class Prise { Possible, HorsPortee, Sechage };

extern const Support Tables[NombrePostes];
Prise EvaluerPrise(const Essai& essai, int index, Point tete);
bool PoserObjet(const Plan& plan, Essai& essai, int index, Point cible);

const char* NomPoste(Poste poste);
using LecteurFichier = bool (*)(const char* chemin, char* texte, decltype(sizeof(0)) capacite);
bool LirePlan(const char* texte, Plan& plan, LecteurFichier lire, char (&fichierEnErreur)[64]);
void Commencer(const Plan& plan, Essai& essai);
Resultat Deposer(const Plan& plan, Essai& essai, Poste poste);
bool Avancer(Essai& essai, float dt);
int EcrireEtat(const Plan& plan, const Essai& essai, char* texte, int capacite);
bool LireEtat(const Plan& plan, const char* texte, Essai& essai);

} // namespace vr14
