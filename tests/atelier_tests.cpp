#include "atelier.h"
#include "piece.h"

#include <cmath>
#include <cstdio>

namespace {
int erreurs = 0;
void Verifier(bool vrai, const char* message) {
    if (!vrai) {
        std::fprintf(stderr, "ECHEC : %s\n", message);
        ++erreurs;
    }
}

bool Pres(float a, float b) { return std::fabs(a - b) < 0.001f; }
}

int main() {
    std::FILE* fichier = std::fopen("data/atelier.txt", "rb");
    if (!fichier) {
        std::fprintf(stderr, "Lancer le test depuis le workspace : data/atelier.txt absent.\n");
        return 2;
    }
    char texte[4096]{};
    const size_t n = std::fread(texte, 1, sizeof(texte) - 1, fichier);
    const bool complet = std::feof(fichier) && !std::ferror(fichier);
    std::fclose(fichier);
    vr14::Plan plan{};
    if (!complet || !n || !vr14::LirePlan(texte, plan)) return 3;
    vr14::Plan invalide{};
    Verifier(!vr14::LirePlan("VR14-PLAN-1 ENCRAGE ENCRAGE SECHAGE CONTROLE 8", invalide), "ordre dupliqué refusé");

    vr14::Essai essai;
    vr14::Commencer(plan, essai);
    Verifier(vr14::Deposer(plan, essai, vr14::Controle) == vr14::Resultat::MauvaisOrdre, "poste trop tôt");
    Verifier(vr14::Deposer(plan, essai, vr14::Preparation) == vr14::Resultat::Accepte, "préparation");
    Verifier(vr14::Deposer(plan, essai, vr14::Encrage) == vr14::Resultat::Accepte, "encrage");
    Verifier(vr14::Deposer(plan, essai, vr14::Sechage) == vr14::Resultat::Accepte, "lancement du séchage");
    vr14::Avancer(essai, 2.25f);
    essai.positions[4].x = 3.75f;
    char etat[1024]{};
    Verifier(vr14::EcrireEtat(plan, essai, etat, sizeof(etat)) > 0, "écriture de l'état");
    vr14::Essai repris;
    Verifier(vr14::LireEtat(plan, etat, repris), "lecture de l'état");
    Verifier(repris.erreurs == 1 && Pres(repris.secondes, 2.25f) && Pres(repris.positions[4].x, 3.75f)
             && Pres(repris.reste, plan.dureeSechage - 2.25f), "reprise de toutes les données");
    Verifier(!vr14::LireEtat(plan, "VR14-ETAT-1 0 1 2 3 8 99 0 0 0", repris) && repris.etape == 3,
             "état invalide sans effacer l'essai courant");
    Verifier(vr14::Deposer(plan, repris, vr14::Controle) == vr14::Resultat::SechageEnCours, "contrôle bloqué");
    Verifier(vr14::Avancer(repris, plan.dureeSechage), "fin du séchage");
    Verifier(!vr14::Avancer(repris, 0.1f), "pas de deuxième notification");
    Verifier(vr14::Deposer(plan, repris, vr14::Controle) == vr14::Resultat::Termine && repris.etape == 4, "fin d'essai");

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
