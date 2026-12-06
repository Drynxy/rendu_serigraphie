
#include "piece.h"
#include <NkCore.hpp>
#include <NkWindow.hpp>
#include <NkRenderer.hpp>

int main() {
    // Initialisation du moteur Nkentseu
    NkCore::init();

    // Création de la fenêtre d'affichage (1280x720)
    NkWindow window("Pièce vide — Salon sous-sol (échelle 1)", 1280, 720);

    // Initialisation du rendu
    NkRenderer renderer(window);

    // Boucle principale
    while (window.is_open()) {
        NkEvent event;
        while (window.poll_event(event)) {
            if (event.type == NkEventType::Closed) {
                window.close();
            }
        }

        renderer.begin_frame();
        renderer.clear();

        // Construction de la pièce vide (sol, murs, plafond, porte, fenêtres)
        nk::draw_piece_vide();

        renderer.end_frame();
        window.swap_buffers();
    }

    NkCore::shutdown();
    return 0;
}
