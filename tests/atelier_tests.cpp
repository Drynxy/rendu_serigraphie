#include "atelier.h"
#include "piece.h"
#include "../src/interface/panneau.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
int erreurs = 0;
void Verifier(bool vrai, const char* message) {
    if (!vrai) {
        std::fprintf(stderr, "ECHEC : %s\n", message);
        ++erreurs;
    }
}

bool Pres(float a, float b) { return std::fabs(a - b) < 0.001f; }

bool LireFichier(const char* chemin, char* texte, size_t capacite) {
    std::FILE* fichier = std::fopen(chemin, "rb");
    if (!fichier) return false;
    const size_t n = std::fread(texte, 1, capacite - 1, fichier);
    const bool complet = n && std::feof(fichier) && !std::ferror(fichier);
    std::fclose(fichier);
    texte[n] = '\0';
    return complet;
}

bool LireSansBac(const char* chemin, char* texte, size_t capacite) {
    return std::strcmp(chemin, "data/objets/bac.objet") != 0 && LireFichier(chemin, texte, capacite);
}
}

int main() {
    for (int i = -1; i < vr14::NombrePostes; ++i) {
        const vr14::Point origine{1.3f, 1.7f, -1.2f};
        const auto d = vr14::TranslationVersPoste(origine, i);
        const auto cible = i < 0 ? vr14::Entree : vr14::Tables[i].centre;
        Verifier(Pres(origine.x + d.x, cible.x) && Pres(d.y, 0)
                 && Pres(origine.z + d.z, cible.z + (i < 0 ? 0 : 0.8f)),
                 "Teleportation horizontale devant chaque poste et retour entree");
    }
    char texte[4096]{};
    char fichierEnErreur[64]{};
    vr14::Plan plan{};
    if (!LireFichier("data/atelier.txt", texte, sizeof(texte)) ||
        !vr14::LirePlan(texte, plan, LireFichier, fichierEnErreur)) {
        std::fprintf(stderr, "Chargement impossible : %s\n", fichierEnErreur);
        return 3;
    }
    const char* noms[] = {"TEE-SHIRT", "ECRAN", "RACLETTE", "ENCRE", "BAC"};
    const int volumes[] = {3, 5, 2, 2, 5};
    for (int i = 0; i < vr14::NombreObjets; ++i) {
        Verifier(std::strcmp(plan.objets[i].nom, noms[i]) == 0 &&
                 plan.objets[i].nombreVolumes == volumes[i], "objet et volumes charges");
    }
    Verifier(!vr14::LirePlan(texte, plan, LireSansBac, fichierEnErreur) &&
             std::strcmp(fichierEnErreur, "data/objets/bac.objet") == 0 &&
             std::strcmp(plan.objets[4].nom, "BAC") == 0, "fichier manquant et plan intact");
    Verifier(!vr14::LirePlan("VR14-PLAN-2 ENCRAGE ENCRAGE SECHAGE CONTROLE 8",
                           plan, LireFichier, fichierEnErreur), "ordre duplique refuse");

    vr14::Essai essai;
    vr14::Commencer(plan, essai);
    using namespace vr14::panneau;
    char conseil[96]{};
    const auto verifierConseil = [&](const vr14::Essai& e, vr14::Point tete, int selection,
                                     int tenu, const char* attendu) {
        Guider(plan, e, tete, selection, tenu, conseil);
        Verifier(std::strstr(conseil, attendu) != nullptr, attendu);
    };
    Retour alerte;
    alerte.Afficher("Refus", true);
    alerte.Actualiser(2);
    Verifier(alerte.texte && alerte.erreur, "refus visible");
    alerte.Actualiser(1);
    Verifier(!alerte.texte && !alerte.erreur, "retour a la consigne");
    verifierConseil(essai, vr14::Entree, 2, -1, "1 : choisir");
    verifierConseil(essai, vr14::Entree, 2, 2, "E : poser");
    verifierConseil(essai, essai.positions[0], 0, -1, "E : saisir");
    verifierConseil(essai, vr14::Entree, 0, 0, "6 : rejoindre");
    verifierConseil(essai, vr14::Tables[0].centre, 0, 0, "F1 : valider");
    const auto verifierPanneau = [](const vr14::Essai& e, int attendu) {
        const auto p = LireProgression(e);
        Verifier(p.validees == attendu, "compteur du panneau");
        for (int i = 0; i < vr14::NombrePostes; ++i) {
            if (i < attendu) Verifier(p.lignes[i] == EtatLigne::Validee, "poste valide");
            if (i == attendu) Verifier(p.lignes[i] == EtatLigne::Active, "poste actif");
            if (i > attendu) Verifier(p.lignes[i] == EtatLigne::Attente, "poste en attente");
        }
    };
    verifierPanneau(essai, 0);
    Verifier(vr14::Deposer(plan, essai, vr14::Controle) == vr14::Resultat::MauvaisOrdre, "poste trop tôt");
    verifierPanneau(essai, 0);
    Verifier(vr14::Deposer(plan, essai, vr14::Preparation) == vr14::Resultat::Accepte, "préparation");
    verifierPanneau(essai, 1);
    Verifier(vr14::Deposer(plan, essai, vr14::Encrage) == vr14::Resultat::Accepte, "encrage");
    verifierPanneau(essai, 2);
    Verifier(vr14::Deposer(plan, essai, vr14::Sechage) == vr14::Resultat::Accepte, "lancement du séchage");
    vr14::Avancer(essai, 2.25f);
    verifierPanneau(essai, 2);
    Verifier(vr14::EvaluerPrise(essai, 0, essai.positions[0]) == vr14::Prise::Sechage,
             "tee-shirt verrouille pendant le sechage");
    vr14::Essai manipulation;
    vr14::Commencer(plan, manipulation);
    for (int i = 0; i < vr14::NombreObjets; ++i) {
        Verifier(vr14::EvaluerPrise(manipulation, i, {0, 1.6f, 0}) == vr14::Prise::HorsPortee &&
                 vr14::EvaluerPrise(manipulation, i, manipulation.positions[i]) == vr14::Prise::Possible,
                 "saisie de chaque objet seulement a portee");
        Verifier(vr14::PoserObjet(plan, manipulation, i, {2.5f, 1.1f, -1.5f}) &&
                 Pres(manipulation.positions[i].x, 2.5f) && manipulation.positions[i].y < 0.2f,
                 "pose de chaque objet au sol");
    }
    Verifier(vr14::PoserObjet(plan, manipulation, 0, vr14::Tables[0].centre) &&
             Pres(manipulation.positions[0].y, 0.87f), "tee-shirt pose a plat sur le poste");
    Verifier(!vr14::PoserObjet(plan, manipulation, 0, {0.25f, 1.1f, -3.45f}) &&
             !vr14::PoserObjet(plan, manipulation, 0, {0, 1.1f, -2}) &&
             Pres(manipulation.positions[0].y, 0.87f), "pose refusee sur le bord ou hors de la piece");
    essai.positions[4].x = 3.75f;
    char etat[1024]{};
    Verifier(vr14::EcrireEtat(plan, essai, etat, sizeof(etat)) > 0, "écriture de l'état");
    vr14::Essai repris;
    Verifier(vr14::LireEtat(plan, etat, repris), "lecture de l'état");
    verifierPanneau(repris, 2);
    verifierConseil(repris, vr14::Entree, 0, -1, "attendez");
    Verifier(repris.erreurs == 1 && Pres(repris.secondes, 2.25f) && Pres(repris.positions[4].x, 3.75f)
             && Pres(repris.reste, plan.dureeSechage - 2.25f), "reprise de toutes les données");
    Verifier(!vr14::LireEtat(plan, "VR14-ETAT-1 0 1 2 3 8 99 0 0 0", repris) && repris.etape == 3,
             "état invalide sans effacer l'essai courant");
    Verifier(vr14::Deposer(plan, repris, vr14::Controle) == vr14::Resultat::SechageEnCours, "contrôle bloqué");
    Verifier(vr14::Avancer(repris, plan.dureeSechage), "fin du séchage");
    verifierPanneau(repris, 3);
    verifierConseil(repris, vr14::Entree, 0, 0, "9 : rejoindre");
    Verifier(!vr14::Avancer(repris, 0.1f), "pas de deuxième notification");
    Verifier(vr14::Deposer(plan, repris, vr14::Controle) == vr14::Resultat::Termine && repris.etape == 4, "fin d'essai");
    verifierPanneau(repris, 4);
    verifierConseil(repris, vr14::Entree, 0, -1, "F10");
    vr14::Commencer(plan, repris);
    verifierPanneau(repris, 0);

    for (int i = 2; i < 4; ++i) {
        const auto& mur = vr14::murs[i];
        vr14::Surface surfaces[4]{};
        Verifier(vr14::SurfacesDuMur(mur, surfaces) == 4, "fenêtre découpée dans le mur");
        const auto fin = vr14::PointDuMur(mur, mur.largeur, vr14::Hauteur);
        Verifier(Pres(fin.x, mur.origine.x) && Pres(fin.z, -4) && Pres(fin.y, 3.2f),
                 "mur latéral dans le plan X constant");
        const auto a = vr14::PointDuMur(mur, mur.ouverture.u, mur.ouverture.bas);
        const auto b = vr14::PointDuMur(mur, mur.ouverture.u + mur.ouverture.largeur,
                                       mur.ouverture.bas + mur.ouverture.hauteur);
        Verifier(Pres(a.x, mur.origine.x) && Pres(b.x, mur.origine.x) &&
                 Pres(a.z - b.z, mur.ouverture.largeur) && Pres(b.y - a.y, mur.ouverture.hauteur),
                 "position et dimensions des deux fenêtres");
    }
    if (!erreurs) std::puts("AtelierTests : parcours, reprise et géométrie OK.");
    return erreurs != 0;
}
