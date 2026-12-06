// Configuration Nkentseu pour la pièce virtuelle : salon_sous_sol
// Généré par le plugin Nkentseu (plugin nkentseu v1.0.0)
// Source : https://github.com/Rihen-Universe/Nkentseu — lecture seule

// Modules moteur nécessaires :
//   - NkWindow    : création de la fenêtre d'affichage
//   - NkRenderer  : rendu graphique 2D/3D de la pièce
//   - NkECS       : entité-composant-système pour les objets de la pièce
//   - NkMath      : mathématiques (vecteurs, matrices, transformations)
//   - NkMemory    : allocateurs personnalisés (pas de new/delete brut)
//   - NkFileSystem: chargement des ressources (textures, modèles)

// Exemple d'initialisation (C++) :
//
// #include <NkCore.hpp>
// #include <NkWindow.hpp>
// #include <NkRenderer.hpp>
//
// int main() {
//     NkCore::init();
//
//     NkWindow window("salon_sous_sol", 1280, 720);
//     NkRenderer renderer(window);
//
//     // Charger la pièce (cotes : salon sous-sol)
//     // longueur du sol = 500 cm, largeur = 400 cm, hauteur plafond = 320 cm
//
//     while (window.is_open()) {
//         NkEvent event;
//         while (window.poll_event(event)) {
//             if (event.type == NkEventType::Closed) {
//                 window.close();
//             }
//         }
//
//         renderer.begin_frame();
//         renderer.render_piece("salon_sous_sol");
//         renderer.end_frame();
//     }
//
//     NkCore::shutdown();
//     return 0;
// }

// Outil de build : jenka (fichiers .jenka)
// Exemple : jenka build --target salon_sous_sol_renderer
