#include "piece.h"
#include "meter.h"
#include <NkCore.hpp>
#include <NkRenderer.hpp>
#include <NkMath.hpp>

namespace nk {

// Dessine un rectangle (mur, sol ou plafond) défini par ses 4 coins
static void draw_quad(
    const NkMath::Vec3& a,
    const NkMath::Vec3& b,
    const NkMath::Vec3& c,
    const NkMath::Vec3& d,
    const NkMath::Color& color
) {
    NkRenderer& renderer = NkRenderer::instance();
    renderer.draw_line(a, b, color, 2.0f);
    renderer.draw_line(b, c, color, 2.0f);
    renderer.draw_line(c, d, color, 2.0f);
    renderer.draw_line(d, a, color, 2.0f);
}

// Dessine un rectangle "découpé" (mur avec porte ou fenêtre) en traçant le contour
// du mur et le contour de l'ouverture.
static void draw_wall_with_opening(
    const NkMath::Vec3& origin,   // coin bas-gauche du mur
    float width,                  // largeur totale du mur
    float height,                 // hauteur totale du mur
    float opening_x,              // position de l'ouverture le long de X (depuis origin)
    float opening_w,              // largeur de l'ouverture
    float opening_h,              // hauteur de l'ouverture
    float opening_bottom_y,       // hauteur du bas de l'ouverture depuis le sol
    const NkMath::Color& wall_color,
    const NkMath::Color& opening_color
) {
    NkRenderer& renderer = NkRenderer::instance();

    // Contour extérieur du mur
    NkMath::Vec3 o = origin;
    NkMath::Vec3 tr(o.x + width, o.y, o.z);
    NkMath::Vec3 br(o.x + width, o.y + height, o.z);
    NkMath::Vec3 bl(o.x, o.y + height, o.z);
    draw_quad(o, tr, br, bl, wall_color);

    // Contour de l'ouverture (porte ou fenêtre)
    NkMath::Vec3 ow1(opening_x, o.y + opening_bottom_y, o.z);
    NkMath::Vec3 ow2(opening_x + opening_w, o.y + opening_bottom_y, o.z);
    NkMath::Vec3 ow3(opening_x + opening_w, o.y + opening_bottom_y + opening_h, o.z);
    NkMath::Vec3 ow4(opening_x, o.y + opening_bottom_y + opening_h, o.z);
    draw_quad(ow1, ow2, ow3, ow4, opening_color);
}

void draw_piece_vide() {
    NkRenderer& renderer = NkRenderer::instance();

    const float L = PieceCotes::sol_longueur_m;   // 5.0 m
    const float W = PieceCotes::sol_largeur_m;    // 4.0 m
    const float H = PieceCotes::plafond_hauteur_m; // 3.2 m

    const NkMath::Color sol_color(0.30f, 0.22f, 0.15f, 1.0f);      // marron sol
    const NkMath::Color mur_color(0.85f, 0.85f, 0.80f, 1.0f);      // gris clair murs
    const NkMath::Color plafond_color(0.90f, 0.90f, 0.88f, 1.0f);  // blanc cassé plafond
    const NkMath::Color opening_color(0.20f, 0.30f, 0.50f, 1.0f);  // bleu pour porte/fenêtres (ouvertures)

    // ================================================================
    // SOL (à y = 0)
    // ================================================================
    draw_quad(
        NkMath::Vec3(0.0f, 0.0f, 0.0f),
        NkMath::Vec3(L, 0.0f, 0.0f),
        NkMath::Vec3(L, 0.0f, W),
        NkMath::Vec3(0.0f, 0.0f, W),
        sol_color
    );

    // ================================================================
    // PLAFOND (à y = H)
    // ================================================================
    draw_quad(
        NkMath::Vec3(0.0f, H, 0.0f),
        NkMath::Vec3(L, H, 0.0f),
        NkMath::Vec3(L, H, W),
        NkMath::Vec3(0.0f, H, W),
        plafond_color
    );

    // ================================================================
    // MURS (4 murs verticaux)
    // ================================================================

    // Mur avant (z = 0, de x=0 à x=L) — contient la porte
    draw_wall_with_opening(
        NkMath::Vec3(0.0f, 0.0f, 0.0f),
        L, H,
        (L - PieceCotes::porte_largeur_m) / 2.0f, // porte centrée
        PieceCotes::porte_largeur_m,
        PieceCotes::porte_hauteur_m,
        0.0f, // porte commence au sol
        mur_color,
        opening_color
    );

    // Mur arrière (z = W, de x=0 à x=L) — plein
    draw_quad(
        NkMath::Vec3(0.0f, 0.0f, W),
        NkMath::Vec3(L, 0.0f, W),
        NkMath::Vec3(L, H, W),
        NkMath::Vec3(0.0f, H, W),
        mur_color
    );

    // Mur gauche (x = 0, de z=0 à z=W) — contient fenêtre 1
    draw_wall_with_opening(
        NkMath::Vec3(0.0f, 0.0f, 0.0f),
        W, H,
        (W - PieceCotes::fenetre1_largeur_m) / 2.0f, // fenêtre centrée
        PieceCotes::fenetre1_largeur_m,
        PieceCotes::fenetre1_hauteur_m,
        0.90f, // fenêtre à 90 cm du sol
        mur_color,
        opening_color
    );

    // Mur droit (x = L, de z=0 à z=W) — contient fenêtre 2
    draw_wall_with_opening(
        NkMath::Vec3(L, 0.0f, 0.0f),
        W, H,
        (W - PieceCotes::fenetre2_largeur_m) / 2.0f, // fenêtre centrée
        PieceCotes::fenetre2_largeur_m,
        PieceCotes::fenetre2_hauteur_m,
        1.10f, // fenêtre à 1,10 m du sol
        mur_color,
        opening_color
    );

    // ================================================================
    // MÈTRE VIRTUEL (règle d'un mètre pour vérification)
    // Posé au sol le long du mur avant, près du coin gauche
    // ================================================================
    Meter::draw(0.25f, 0.02f, 0.25f);

    // Vérification automatique des cotes (affichée en console)
    NkCore::log("=== Vérification des cotes (échelle 1, tolérance +/- 2 cm) ===");
    NkCore::log("Sol  : longueur %.2f m (réel 5.00 m) %s",
        L, Meter::verify(L, 5.00f) ? "OK" : "ECART");
    NkCore::log("Sol  : largeur  %.2f m (réel 4.00 m) %s",
        W, Meter::verify(W, 4.00f) ? "OK" : "ECART");
    NkCore::log("Plafond: hauteur  %.2f m (réel 3.20 m) %s",
        H, Meter::verify(H, 3.20f) ? "OK" : "ECART");
    NkCore::log("Porte : largeur  %.2f m (réel 1.16 m) %s",
        PieceCotes::porte_largeur_m,
        Meter::verify(PieceCotes::porte_largeur_m, 1.16f) ? "OK" : "ECART");
    NkCore::log("Porte : hauteur  %.2f m (réel 2.10 m) %s",
        PieceCotes::porte_hauteur_m,
        Meter::verify(PieceCotes::porte_hauteur_m, 2.10f) ? "OK" : "ECART");
    NkCore::log("Fen1 : largeur  %.2f m (réel 1.26 m) %s",
        PieceCotes::fenetre1_largeur_m,
        Meter::verify(PieceCotes::fenetre1_largeur_m, 1.26f) ? "OK" : "ECART");
    NkCore::log("Fen1 : hauteur  %.2f m (réel 1.39 m) %s",
        PieceCotes::fenetre1_hauteur_m,
        Meter::verify(PieceCotes::fenetre1_hauteur_m, 1.39f) ? "OK" : "ECART");
    NkCore::log("Fen2 : largeur  %.2f m (réel 0.70 m) %s",
        PieceCotes::fenetre2_largeur_m,
        Meter::verify(PieceCotes::fenetre2_largeur_m, 0.70f) ? "OK" : "ECART");
    NkCore::log("Fen2 : hauteur  %.2f m (réel 0.50 m) %s",
        PieceCotes::fenetre2_hauteur_m,
        Meter::verify(PieceCotes::fenetre2_hauteur_m, 0.50f) ? "OK" : "ECART");
    NkCore::log("=== Fin de vérification ===");
}

} // namespace nk
