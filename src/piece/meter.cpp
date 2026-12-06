#include "meter.h"
#include <NkCore.hpp>
#include <NkRenderer.hpp>
#include <NkMath.hpp>

namespace nk {

void Meter::draw(float x, float y, float z) {
    // Dessin d'une règle d'un mètre : une ligne fine avec des repères tous les 10 cm
    NkRenderer& renderer = NkRenderer::instance();

    // Corps de la règle (ligne de 1.0 m le long de X)
    renderer.draw_line(
        NkMath::Vec3(x, y, z),
        NkMath::Vec3(x + length_m, y, z),
        NkMath::Color(0.9f, 0.9f, 0.9f, 1.0f), // gris clair
        2.0f // épaisseur
    );

    // Repères tous les 10 cm (0.1 m)
    for (int i = 0; i <= 10; ++i) {
        float t = i * 0.1f;
        float h = (i % 5 == 0) ? 0.05f : 0.025f; // repère plus long tous les 50 cm
        renderer.draw_line(
            NkMath::Vec3(x + t, y, z),
            NkMath::Vec3(x + t, y + h, z),
            NkMath::Color(1.0f, 1.0f, 1.0f, 1.0f),
            3.0f
        );
    }

    // Étiquette "1 m" à l'extrémité
    renderer.draw_text(x + length_m / 2.0f, y + 0.08f, z, "1 m", NkMath::Color(1.0f, 1.0f, 1.0f, 1.0f));
}

bool Meter::verify(float measured_m, float real_m, float tolerance_m) {
    float diff = measured_m - real_m;
    if (diff < 0.0f) diff = -diff;
    return diff <= tolerance_m;
}

} // namespace nk
