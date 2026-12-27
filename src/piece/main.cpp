#include "piece.h"
#include "../interface/panneau.h"
#include "../interface/son_sechoir.h"
#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKFileSystem/NkFile.h"
#include "NKLogger/NkLog.h"
#include "NKMath/NkFunctions.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Tools/Render2D/NkRender2D.h"
#include "NKRenderer/Tools/Text/NkTextRenderer.h"
#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKAudio/NkAudio.h"
#include "NKXR/NKXR.h"

#include <cstdio>
#include <windows.h>

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace xr = nkentseu::xr;
namespace vr = vr14;

namespace {
constexpr char Etat[] = "atelier-vr14.save";
constexpr const char* Etiquettes[] = {"F1 Preparation", "F2 Encrage", "F3 Sechage", "F4 Controle"};

bool LireFichier(const char* chemin, char* texte, usize capacite) {
    NkFile f(chemin, NkFileMode::NK_READ_BINARY);
    if (!f.IsOpen()) return false;
    const auto taille = f.GetSize();
    if (taille <= 0 || static_cast<usize>(taille) >= capacite) return false;
    if (f.Read(texte, static_cast<usize>(taille)) != static_cast<usize>(taille)) return false;
    texte[taille] = '\0';
    return true;
}

bool Sauver(const vr::Plan& plan, const vr::Essai& essai) {
    char texte[1024]{};
    const int longueur = vr::EcrireEtat(plan, essai, texte, sizeof(texte));
    if (longueur < 0) return false;
    char temporaire[64]{};
    std::snprintf(temporaire, sizeof(temporaire), "atelier-vr14.save.%lu.tmp",
                  static_cast<unsigned long>(GetCurrentProcessId()));
    {
        NkFile f(temporaire, NkFileMode::NK_WRITE_BINARY);
        if (!f.IsOpen() || f.Write(texte, static_cast<usize>(longueur)) != static_cast<usize>(longueur)) return false;
        f.Flush();
    }
    return MoveFileExA(temporaire, Etat,
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}

void JournalEssai(const vr::Essai& essai) {
    NkFile f("essais-vr14.csv", NkFileMode::NK_APPEND_BINARY);
    if (!f.IsOpen()) {
        logger.Errorf("[VR14] Impossible d'ouvrir essais-vr14.csv.\n");
        return;
    }
    if (f.GetSize() == 0) {
        constexpr char colonnes[] = "erreurs_ordre,secondes\n";
        f.Write(colonnes, sizeof(colonnes) - 1);
    }
    char ligne[96]{};
    const int n = std::snprintf(ligne, sizeof(ligne), "%d,%.3f\n", essai.erreurs, double(essai.secondes));
    if (n > 0 && n < int(sizeof(ligne))) f.Write(ligne, static_cast<usize>(n));
}

NkVec3f VersOeil(const xr::NkXrView& vue, vr::Point p) {
    return vue.orientation.Conjugate() * (NkVec3f{p.x, p.y, p.z} - vue.position);
}

NkVec2f Projeter(const xr::NkXrView& vue, NkRectF panneau, NkVec3f p) {
    const float l = math::NkTan(vue.fov.angleLeft), r = math::NkTan(vue.fov.angleRight);
    const float t = math::NkTan(vue.fov.angleUp), b = math::NkTan(vue.fov.angleDown);
    return {panneau.x + panneau.w * ((p.x / -p.z - l) / (r - l)),
            panneau.y + panneau.h * ((t - p.y / -p.z) / (t - b))};
}

struct Oeil {
    const xr::NkXrView& vue;
    NkRectF panneau;
    NkRender2D& dessin;
    NkTextRenderer* texte;

    void Ligne(vr::Point depart, vr::Point arrivee, NkVec4f couleur, float epaisseur = 1.5f) {
        constexpr float proche = -0.06f;
        auto a = VersOeil(vue, depart), b = VersOeil(vue, arrivee);
        if (a.z > proche && b.z > proche) return;
        if ((a.z > proche) != (b.z > proche)) {
            const auto coupe = a + (b - a) * ((proche - a.z) / (b.z - a.z));
            if (a.z > proche) a = coupe;
            else b = coupe;
        }
        auto p = Projeter(vue, panneau, a), q = Projeter(vue, panneau, b);
        const float dx = q.x - p.x, dy = q.y - p.y;
        const float pentes[4] = {-dx, dx, -dy, dy};
        const float marges[4] = {p.x - panneau.x, panneau.x + panneau.w - p.x,
                                 p.y - panneau.y, panneau.y + panneau.h - p.y};
        float debut = 0, fin = 1;
        for (int i = 0; i < 4; ++i) {
            if (pentes[i] == 0) {
                if (marges[i] < 0) return;
                continue;
            }
            const float alpha = marges[i] / pentes[i];
            if (pentes[i] < 0 && alpha > debut) debut = alpha;
            if (pentes[i] > 0 && alpha < fin) fin = alpha;
        }
        if (debut <= fin) dessin.DrawLine({p.x + dx * debut, p.y + dy * debut},
                                         {p.x + dx * fin, p.y + dy * fin}, couleur, epaisseur);
    }

    void Contour(const vr::Surface& s, NkVec4f couleur) {
        for (int i = 0; i < 4; ++i) Ligne(s.coins[i], s.coins[(i + 1) % 4], couleur);
    }

    void Surface(const vr::Surface& s, NkVec4f couleur) {
        constexpr float proche = -0.06f;
        NkVec3f local[4]{};
        for (int i = 0; i < 4; ++i) local[i] = VersOeil(vue, s.coins[i]);
        NkVec2f a[12]{}, b[12]{};
        int nombre = 0;
        for (int i = 0; i < 4; ++i) {
            const auto p = local[i], q = local[(i + 1) % 4];
            if (p.z <= proche) a[nombre++] = Projeter(vue, panneau, p);
            if ((p.z <= proche) != (q.z <= proche)) {
                a[nombre++] = Projeter(vue, panneau, p + (q - p) * ((proche - p.z) / (q.z - p.z)));
            }
        }
        const auto marge = [&](NkVec2f p, int bord) {
            switch (bord) {
                case 0: return p.x - panneau.x;
                case 1: return panneau.x + panneau.w - p.x;
                case 2: return p.y - panneau.y;
                default: return panneau.y + panneau.h - p.y;
            }
        };
        for (int bord = 0; bord < 4 && nombre >= 3; ++bord) {
            int gardes = 0;
            for (int i = 0; i < nombre; ++i) {
                const auto p = a[i], q = a[(i + 1) % nombre];
                const float mp = marge(p, bord), mq = marge(q, bord);
                if (mp >= 0) b[gardes++] = p;
                if ((mp >= 0) != (mq >= 0)) {
                    const float t = mp / (mp - mq);
                    b[gardes++] = {p.x + (q.x - p.x) * t, p.y + (q.y - p.y) * t};
                }
            }
            nombre = gardes;
            for (int i = 0; i < nombre; ++i) a[i] = b[i];
        }
        for (int i = 1; i + 1 < nombre; ++i) dessin.FillTriangle(a[0], a[i], a[i + 1], couleur);
    }

    void Boite(vr::Point centre, vr::Point taille, NkVec4f couleur, bool pleine = true) {
        vr::Point coins[8]{};
        for (int i = 0; i < 8; ++i) {
            coins[i] = {centre.x + taille.x * ((i & 1) ? 0.5f : -0.5f),
                        centre.y + taille.y * ((i & 2) ? 0.5f : -0.5f),
                        centre.z + taille.z * ((i & 4) ? 0.5f : -0.5f)};
        }
        // Le dessus coloré distingue les états du tee-shirt et les objets.
        if (pleine) Surface({{coins[2], coins[3], coins[7], coins[6]}}, couleur);
        for (int bit = 1; bit <= 4; bit *= 2)
            for (int i = 0; i < 8; ++i) if (!(i & bit)) Ligne(coins[i], coins[i | bit], couleur, 2);
    }

    void PanneauAtelier(const vr::Plan& plan, const vr::Essai& essai, const char* statut, bool erreur) {
        using namespace vr14::panneau;
        if (!texte || vue.position.z <= Z) return;
        // Projeter l'ancrage mural par œil. Garder les lignes horizontales même
        // lorsque le mur est vu de biais et réduire le format près des postes.
        const auto centre = VersOeil(vue, {Centre, (Haut + Bas) * 0.5f, Z});
        if (centre.z >= -0.12f) return;
        const auto pixel = Projeter(vue, panneau, centre);
        const float focale = panneau.w / (math::NkTan(vue.fov.angleRight) - math::NkTan(vue.fov.angleLeft));
        const float largeurMur = 2 * DemiLargeur * focale / -centre.z;
        const float marge = 0.035f * panneau.w;
        const float limite = panneau.w - 2 * marge;
        const float largeur = largeurMur < limite ? largeurMur : limite;
        const float pas = largeur * 0.068f < panneau.h * 0.075f ? largeur * 0.068f : panneau.h * 0.075f;
        const float hauteur = 6 * pas;
        if (pas < 15 || pixel.x + largeurMur / 2 <= panneau.x ||
            pixel.x - largeurMur / 2 >= panneau.x + panneau.w ||
            pixel.y + largeurMur * 0.21f <= panneau.y || pixel.y - hauteur / 2 >= panneau.y + panneau.h) return;
        float x = pixel.x - largeur / 2;
        float y = pixel.y - hauteur / 2;
        if (x < panneau.x + marge) x = panneau.x + marge;
        if (x + largeur > panneau.x + panneau.w - marge) x = panneau.x + panneau.w - marge - largeur;
        if (y < panneau.y + marge) y = panneau.y + marge;
        if (y + hauteur > panneau.y + panneau.h - marge) y = panneau.y + panneau.h - marge - hauteur;
        const auto police = texte->GetDefaultFont();
        dessin.FillRect({x - 2, y - 2, largeur + 4, hauteur + 4}, {0.02f, 0.05f, 0.09f, 1});
        const auto ligne = [&](int index, const char* message, NkVec4f couleur) {
            const float haut = y + index * pas;
            dessin.FillRect({x, haut + 1, largeur, pas - 2}, couleur);
            float taille = pas * 0.68f;
            const float disponible = largeur - 24;
            const float mesure = texte->CalcTextWidth(message, police, taille);
            if (mesure > disponible) taille *= disponible / mesure;
            const float longueur = texte->CalcTextWidth(message, police, taille);
            // DrawText attend la ligne de base, et non le haut des lettres.
            const float base = haut + pas * 0.5f + taille * 0.27f;
            texte->DrawText({x + (largeur - longueur) / 2, base}, message, police, taille);
        };
        const auto progression = LireProgression(essai);
        char contenu[96]{};
        std::snprintf(contenu, sizeof(contenu), "SERIGRAPHIE  %d/%d | %.0f s | Erreurs : %d",
                      progression.validees, vr::NombrePostes, double(essai.secondes), essai.erreurs);
        ligne(0, contenu, {0.02f, 0.23f, 0.27f, 1});
        for (int i = 0; i < vr::NombrePostes; ++i) {
            const auto etat = progression.lignes[i];
            const auto* poste = Etiquettes[plan.ordre[i]];
            const bool active = etat == EtatLigne::Active;
            const bool validee = etat == EtatLigne::Validee;
            const NkVec4f fond = active ? NkVec4f{0.55f, 0.22f, 0.025f, 1} :
                                 validee ? NkVec4f{0.025f, 0.30f, 0.20f, 1} :
                                           NkVec4f{0.055f, 0.10f, 0.16f, 1};
            if (active && essai.reste > 0)
                std::snprintf(contenu, sizeof(contenu), "%d. %s | %.1f s restantes", i + 1, poste, double(essai.reste));
            else
                std::snprintf(contenu, sizeof(contenu), "%d. %s | %s", i + 1, poste,
                              validee ? "OK" : active ? "A FAIRE" : "En attente");
            ligne(i + 1, contenu, fond);
        }
        ligne(5, statut, erreur ? NkVec4f{0.49f, 0.045f, 0.045f, 1} : NkVec4f{0.025f, 0.12f, 0.19f, 1});
    }

    void Etiquette(vr::Point p, const char* libelle) {
        if (!texte) return;
        const auto local = VersOeil(vue, p);
        if (local.z >= -0.12f) return;
        const auto pixel = Projeter(vue, panneau, local);
        const auto police = texte->GetDefaultFont();
        const float largeur = texte->CalcTextWidth(libelle, police, 14);
        const float x = pixel.x - largeur * 0.5f;
        if (x < panneau.x + 4 || x + largeur > panneau.x + panneau.w - 4 ||
            pixel.y < panneau.y + 4 || pixel.y + 19 > panneau.y + panneau.h) return;
        dessin.FillRect({x - 3, pixel.y - 1, largeur + 6, 19}, {0.05f, 0.08f, 0.13f, 0.95f});
        texte->DrawText({x, pixel.y + 12}, libelle, police, 14);
    }
};

void Dessiner(Oeil& oeil, const vr::Plan& plan, const vr::Essai& essai, int selection, int tenu, vr::Point positionTenue, const char* statut, bool erreur) {
    const NkVec4f structure{0.40f, 0.55f, 0.66f, 1};
    oeil.dessin.FillRect(oeil.panneau, {0.035f, 0.055f, 0.08f, 1});
    oeil.Surface({{{0, 0, 0}, {5, 0, 0}, {5, 0, -4}, {0, 0, -4}}}, {0.12f, 0.17f, 0.22f, 1});
    oeil.Surface({{{0, 3.2f, 0}, {5, 3.2f, 0}, {5, 3.2f, -4}, {0, 3.2f, -4}}}, {0.19f, 0.24f, 0.29f, 1});
    for (const auto& mur : vr::murs) {
        vr::Surface surfaces[4]{};
        const int n = vr::SurfacesDuMur(mur, surfaces);
        for (int i = 0; i < n; ++i) {
            oeil.Surface(surfaces[i], {0.15f, 0.23f, 0.31f, 0.75f});
            oeil.Contour(surfaces[i], structure);
        }
    }
    for (int x = 0; x <= 5; ++x)
        oeil.Ligne({float(x), 0, 0}, {float(x), 0, -4}, structure);
    for (int z = 0; z >= -4; --z)
        oeil.Ligne({0, 0, float(z)}, {5, 0, float(z)}, structure);
    oeil.Ligne({0.25f, 0.06f, -1.05f}, {1.25f, 0.06f, -1.05f}, {0.95f, 0.94f, 0.76f, 1}, 3);
    for (int i = 0; i <= 10; ++i) {
        const float x = 0.25f + float(i) / 10;
        oeil.Ligne({x, 0.06f, -1.05f}, {x, i % 5 == 0 ? 0.12f : 0.09f, -1.05f}, {0.95f, 0.94f, 0.76f, 1});
    }
    for (int p = 0; p < vr::NombrePostes; ++p) {
        const bool actif = essai.etape < vr::NombrePostes && plan.ordre[essai.etape] == p && essai.reste <= 0;
        oeil.Boite(vr::Tables[p].centre, vr::Tables[p].taille,
                   actif ? NkVec4f{0.19f, 0.68f, 0.56f, 1} : NkVec4f{0.26f, 0.37f, 0.49f, 1});
    }
    const NkVec4f couleurs[] = {{0.83f, 0.84f, 0.89f, 1}, {0.79f, 0.56f, 0.19f, 1},
                               {0.37f, 0.30f, 0.74f, 1}, {0.13f, 0.59f, 0.76f, 1}, {0.20f, 0.72f, 0.37f, 1}};
    for (int i = 0; i < vr::NombreObjets; ++i) {
        const auto p = i == tenu ? positionTenue : essai.positions[i];
        const auto& objet = plan.objets[i];
        auto couleur = couleurs[essai.etape];
        if (i != 0) {
            couleur = i == selection ? NkVec4f{0.96f, 0.73f, 0.28f, 1} : NkVec4f{0.65f, 0.42f, 0.26f, 1};
        }
        for (int j = 0; j < objet.nombreVolumes; ++j) {
            const auto& volume = objet.volumes[j];
            oeil.Boite({p.x + volume.centre.x, p.y + volume.centre.y, p.z + volume.centre.z},
                       volume.taille, couleur);
        }
        if (i == selection) oeil.Etiquette({p.x, p.y + 0.16f, p.z}, plan.objets[i].nom);
    }
    oeil.PanneauAtelier(plan, essai, statut, erreur);
    for (int p = 0; p < vr::NombrePostes; ++p) oeil.Etiquette({vr::Tables[p].centre.x, 1.24f, vr::Tables[p].centre.z}, Etiquettes[p]);
    if (essai.etape < vr::NombrePostes && essai.reste <= 0) {
        const auto p = vr::Tables[plan.ordre[essai.etape]].centre;
        oeil.Etiquette({p.x, 1.44f, p.z}, "ETAPE EN COURS");
    }
    if (essai.reste > 0) {
        char texte[48]{};
        std::snprintf(texte, sizeof(texte), "Sechage : %.1f s", double(essai.reste));
        oeil.Etiquette({vr::Tables[vr::Sechage].centre.x, 1.44f, vr::Tables[vr::Sechage].centre.z}, texte);
    }
    oeil.Etiquette({0.75f, 0.14f, -1.05f}, "1 m");
}
} // namespace

int nkmain(const NkEntryState& etat) {
    vr::Plan plan{};
    char donnees[4096]{};
    char fichierEnErreur[64]{};
    if (!LireFichier("data/atelier.txt", donnees, sizeof(donnees)) ||
        !vr::LirePlan(donnees, plan, LireFichier, fichierEnErreur)) {
        logger.Errorf("[VR14] Fichier invalide ou absent : %s. Lancer depuis la racine.\n",
                     fichierEnErreur[0] ? fichierEnErreur : "data/atelier.txt");
        return 1;
    }
    bool prediction = true;
    bool mono = false, stereo = false;
    float ipd = 0.064f;
    uint64 limite = 0, chauffe = 120;
    bool benchmark = false;
    struct Mesure { double cpuMs, totalMs; };
    constexpr uint64 capacite = 20000;
    static Mesure mesures[capacite];
    for (usize i = 0; i < etat.args.Size(); ++i) {
        if (etat.args[i] == "--test-son") return vr::TesterSonSechoir();
        if (etat.args[i] == "--benchmark") benchmark = true;
        if (etat.args[i] == "--chauffe") {
            unsigned long long n = 0;
            char extra = 0;
            if (++i >= etat.args.Size() || std::sscanf(etat.args[i].CStr(), "%llu%c", &n, &extra) != 1 || n > capacite) return 2;
            chauffe = n;
        }
        if (etat.args[i] == "--mono") mono = true;
        if (etat.args[i] == "--stereo") stereo = true;
        if (etat.args[i] == "--sans-prediction") prediction = false;
        if (i + 1 < etat.args.Size() && etat.args[i] == "--images") etat.args[i + 1].ToUInt64(limite);
        if (i + 1 < etat.args.Size() && etat.args[i] == "--ipd") {
            float mm = 0;
            if (std::sscanf(etat.args[i + 1].CStr(), "%f", &mm) != 1 || !(mm >= 45 && mm <= 80)) return 2;
            ipd = mm / 1000;
        }
    }
    if (benchmark) {
        if (!limite || limite > capacite) return 2;
        limite += chauffe;
    }
    if (mono && stereo) {
        logger.Errorf("[VR14] Choisir --mono ou --stereo, pas les deux.\n");
        return 2;
    }
    // Les deux poses XR restent nécessaires au suivi de la tête et au son.
    const int vuesDessinees = mono ? 1 : xr::NK_XR_EYE_COUNT;
    NkWindowConfig config;
    config.title = mono ? "VR-14 | Atelier de serigraphie (mono)" : "VR-14 | Atelier de serigraphie (stereo)";
    config.width = 1280;
    config.height = 720;
    config.centered = true;
    config.vsync = true;
    NkWindow fenetre(config);
    if (!fenetre.IsValid()) return 3;
    xr::NkXrSessionDesc desc;
    desc.window = &fenetre;
    desc.ipdMeters = ipd;
    if (benchmark) desc.simulator.poseFixed = true;
    desc.simulator.position = {vr::Entree.x, vr::Entree.y, vr::Entree.z};
    auto* session = xr::NkXrSession::Create(desc);
    if (!session) return 4;
    NkDeviceInitInfo init{};
    init.surface = fenetre.GetSurfaceDesc();
    init.width = fenetre.GetSize().x;
    init.height = fenetre.GetSize().y;
    auto* device = NkDeviceFactory::CreateAutoDetect(init);
    auto* rendu = device ? NkRenderer::Create(device, NkRendererConfig::For2D(init.api, init.width, init.height)) : nullptr;
    if (!rendu || !rendu->Initialize()) {
        if (rendu) NkRenderer::Destroy(rendu);
        if (device) NkDeviceFactory::Destroy(device);
        xr::NkXrSession::Destroy(session);
        return 5;
    }

    using namespace nkentseu::audio;
    auto& audio = AudioEngine::Instance();
    AudioEngineConfig configSon{};
    configSon.channels = 2;
    const bool audioActif = audio.Initialize(configSon);
    bool signalEnAttente = false;
    AudioSample son = audioActif ? AudioLoader::Load("data/sechage.wav") : AudioSample{};
    if (!son.IsValid()) logger.Warnf("[VR14] Le signal de sechage n'est pas disponible.\n");
    vr::Essai essai;
    vr::Commencer(plan, essai);
    int selection = 0;
    int tenu = -1;
    vr::Point positionTenue{};
    vr::panneau::Retour retour;
    char refus[64]{};
    vr::Point tete = vr::Entree;
    NkVec3f decalage{0, 0, 0};
    int destination = -2; // -2 aucune demande, -1 entrée
    bool ouvert = true;
    uint64 images = 0;
    uint64 echecsXr = 0;
    unsigned sansImage = 0;
    auto precedent = xr::NkXrSession::Now();
    const auto debut = precedent;
    while (ouvert && fenetre.IsOpen() && (!limite || images < limite)) {
        const auto debutImage = benchmark ? xr::NkXrSession::Now() : 0;
        double cpuMs = 0;
        retour.Actualiser(float(double(xr::NkXrSession::Now() - precedent) / 1e9));
        NkEvent* evenement = nullptr;
        while (NkEvents().PollEvent(evenement)) {
            if (evenement->As<NkWindowCloseEvent>()) ouvert = false;
            if (const auto* redim = evenement->As<NkWindowResizeEvent>()) {
                if (redim->GetWidth() && redim->GetHeight()) rendu->OnResize(redim->GetWidth(), redim->GetHeight());
            }
            const auto* touche = evenement->As<NkKeyPressEvent>();
            if (!touche) continue;
            const auto key = touche->GetKey();
            if (benchmark) {
                if (key == NkKey::NK_ESCAPE) ouvert = false;
                continue;
            }
            const int cible = int(key) - int(NkKey::NK_NUM6);
            if (key == NkKey::NK_NUM0) destination = -1;
            else if (cible >= 0 && cible < vr::NombrePostes) destination = cible;
            const int numero = int(key) - int(NkKey::NK_NUM1);
            if (destination != -2) retour = {};
            if (numero >= 0 && numero < vr::NombreObjets) {
                if (tenu < 0) {
                    selection = numero;
                    retour = {};
                } else retour.Afficher("Mains prises : E pour poser", true);
            }
            if (key == NkKey::NK_ESCAPE) ouvert = false;
            if (key == NkKey::NK_F5) {
                const bool ok = Sauver(plan, essai);
                retour.Afficher(ok ? "Sauvegarde ecrite" : "Echec de sauvegarde", !ok);
            }
            if (key == NkKey::NK_F9) {
                const bool charge = LireFichier(Etat, donnees, sizeof(donnees)) && vr::LireEtat(plan, donnees, essai);
                if (charge) {
                    tenu = -1;
                    signalEnAttente = false;
                }
                retour.Afficher(charge ? "Essai recharge" : "Sauvegarde absente ou invalide", !charge);
            }
            if (key == NkKey::NK_F10) {
                vr::Commencer(plan, essai);
                signalEnAttente = false;
                tenu = -1;
                selection = 0;
                retour = {};
            }
            if (key == NkKey::NK_E) {
                if (tenu >= 0) {
                    if (vr::PoserObjet(plan, essai, tenu, positionTenue)) {
                        tenu = -1;
                        retour = {};
                    } else {
                        retour.Afficher("Pose refusee : visez une zone plane", true);
                    }
                } else {
                    switch (vr::EvaluerPrise(essai, selection, tete)) {
                        case vr::Prise::Possible:
                            tenu = selection;
                            positionTenue = essai.positions[selection];
                            retour = {};
                            break;
                        case vr::Prise::Sechage: retour.Afficher("Tee-shirt en cours de sechage", true); break;
                        case vr::Prise::HorsPortee: retour.Afficher("Trop loin : approchez-vous de l'objet", true); break;
                    }
                }
            }
            const int poste = int(key) - int(NkKey::NK_F1);
            if (poste >= 0 && poste < vr::NombrePostes) {
                const auto p = vr::Tables[poste].centre;
                if (essai.reste > 0 || essai.etape == vr::NombrePostes) {
                    retour = {};
                    continue;
                }
                if (tenu != 0) {
                    retour.Afficher(tenu < 0 ? "Tee-shirt requis : 1 puis E" : "Mauvais objet : E pour poser", true);
                    continue;
                }
                if (!vr::panneau::APortee(static_cast<vr::Poste>(poste), tete)) {
                    std::snprintf(refus, sizeof(refus), "Trop loin | %d : rejoindre %s",
                                  6 + plan.ordre[essai.etape], vr::NomPoste(plan.ordre[essai.etape]));
                    retour.Afficher(refus, true);
                    continue;
                }
                const int avant = essai.etape;
                const auto resultat = vr::Deposer(plan, essai, static_cast<vr::Poste>(poste));
                if (resultat == vr::Resultat::MauvaisOrdre) {
                    const auto* attendu = vr::NomPoste(plan.ordre[essai.etape]);
                    std::snprintf(refus, sizeof(refus), "Trop tot : %s d'abord", attendu);
                    retour.Afficher(refus, true);
                    logger.Warnf("[VR14] Mauvais ordre. Poste attendu : %s\n", attendu);
                } else if (essai.etape != avant) {
                    vr::PoserObjet(plan, essai, 0, p);
                    tenu = -1;
                    retour = {};
                    if (resultat == vr::Resultat::Termine) JournalEssai(essai);
                }
            }
        }
        if (!ouvert) break;
        xr::NkXrEvent e{};
        while (session->PollEvent(e)) {
            if (e.type == xr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED &&
                e.state == xr::NkXrSessionState::NK_XR_STATE_READY) session->Begin();
        }
        const auto maintenant = xr::NkXrSession::Now();
        if (vr::Avancer(essai, float(double(maintenant - precedent) / 1e9))) {
            retour.Afficher("Sechage termine : reprenez le tee-shirt");
            signalEnAttente = son.IsValid();
        }
        precedent = maintenant;
        const auto imagesAvant = images;
        xr::NkXrFrameState frame{};
        if (!session->WaitFrame(frame) || !session->BeginFrame()) {
            if (limite && ++sansImage >= 180) break;
            continue;
        }
        xr::NkXrView vues[xr::NK_XR_EYE_COUNT]{};
        const xr::NkXrSpace monde(xr::NkXrSpaceType::NK_XR_SPACE_STAGE);
        const bool vuesOk = session->LocateViews(monde, prediction ? frame.predictedDisplayTime : maintenant, vues);
        if (vuesOk) {
            if (destination != -2) {
                const auto centre = (vues[0].position + vues[1].position) * 0.5f;
                const auto d = vr::TranslationVersPoste({centre.x, centre.y, centre.z}, destination);
                decalage = NkVec3f{d.x, 0, d.z};
                destination = -2;
            }
            for (auto& vue : vues) vue.position = vue.position + decalage;
            const auto p = (vues[0].position + vues[1].position) * 0.5f;
            tete = {p.x, p.y, p.z};
            const auto avant = vues[0].orientation * NkVec3f{0, 0, -1};
            if (audioActif) {
                audio.SetListenerPosition(p.x, p.y, p.z);
                const auto haut = vues[0].orientation * NkVec3f{0, 1, 0};
                audio.SetListenerOrientation(avant.x, avant.y, avant.z, haut.x, haut.y, haut.z);
                // Attendre une pose valide, téléportation comprise, avant la lecture.
                if (signalEnAttente) {
                    signalEnAttente = false;
                    if (!audio.Play(son, vr::SignalSechoir()).IsValid())
                        logger.Warnf("[VR14] Lecture du signal de sechage impossible.\n");
                }
            }
            if (tenu >= 0) positionTenue = {p.x + avant.x * 0.65f, p.y - 0.30f, p.z + avant.z * 0.65f};
        }
        const auto dimensions = fenetre.GetSize();
        if (benchmark && images && (dimensions.x != init.width || dimensions.y != init.height))
            ouvert = false;
        if (vuesOk && dimensions.x && dimensions.y && rendu->BeginFrame()) {
            const float demi = float(dimensions.x) * 0.5f;
            if (auto* dessin = rendu->GetRender2D()) {
                const auto debutVues = benchmark ? xr::NkXrSession::Now() : 0;
                char consigne[96]{};
                vr::panneau::Guider(plan, essai, tete, selection, tenu, consigne);
                // Même surface par œil dans les deux modes, sans dupliquer la vue gauche.
                if (mono) dessin->FillRect({demi, 0, demi, float(dimensions.y)}, {0, 0, 0, 1});
                if (!benchmark && images == 0)
                    logger.Infof("[VR14] mode=%s vues=%d largeur_oeil=%.1f hauteur_oeil=%d\n",
                                 mono ? "mono" : "stereo", vuesDessinees, double(demi), int(dimensions.y));
                for (int i = 0; i < vuesDessinees; ++i) {
                    Oeil oeil{vues[i], {i * demi, 0, demi, float(dimensions.y)}, *dessin, rendu->GetTextRenderer()};
                    Dessiner(oeil, plan, essai, selection, tenu, positionTenue,
                             retour.texte ? retour.texte : consigne, retour.erreur);
                }
                if (benchmark) cpuMs = double(xr::NkXrSession::Now() - debutVues) / 1e6;
                ++images;
            }
            rendu->Present();
            rendu->EndFrame();
        }
        xr::NkXrFrameEndInfo fin{};
        fin.displayTime = frame.predictedDisplayTime;
        if (!session->EndFrame(fin)) ++echecsXr;
        if (benchmark && images != imagesAvant && images > chauffe)
            mesures[imagesAvant - chauffe] = {cpuMs, double(xr::NkXrSession::Now() - debutImage) / 1e6};
        if (images != imagesAvant) sansImage = 0;
        else if (limite && ++sansImage >= 180) break;
    }
    // Sortie différée pour que le formatage et les écritures restent hors mesure.
    if (benchmark && images == limite && ouvert && !echecsXr) {
        std::printf("S4_META;%s;%s;%d;%d;%d;%d;%llu\n", mono ? "mono" : "stereo",
                    NkGraphicsApiName(init.api), vuesDessinees, int(init.width), int(init.height),
                    int(prediction), (unsigned long long)chauffe);
        for (uint64 i = 0; i < images - chauffe; ++i)
            std::printf("S4_FRAME;%llu;%.6f;%.6f\n", (unsigned long long)(i + 1),
                        mesures[i].cpuMs, mesures[i].totalMs);
        std::fflush(stdout);
    }
    if (images && !benchmark) logger.Infof("[VR14] backend=%s prediction=%d images=%llu moyenne_ms=%.3f echecs_EndFrame=%llu mode=%s\n",
                             NkGraphicsApiName(init.api), int(prediction), (unsigned long long)images,
                             double(xr::NkXrSession::Now() - debut) / 1e6 / double(images),
                             (unsigned long long)echecsXr, mono ? "mono" : "stereo");
    if (audioActif) audio.Shutdown();
    if (son.IsValid()) AudioLoader::Free(son);
    xr::NkXrSession::Destroy(session);
    NkRenderer::Destroy(rendu);
    NkDeviceFactory::Destroy(device);
    return (!benchmark || ouvert) && images && !echecsXr && (!limite || images == limite) ? 0 : 6;
}
