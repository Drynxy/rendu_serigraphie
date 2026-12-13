# Scène et simulateur

`piece.cpp` construit les segments des murs dans leur repère local et laisse les découpes de porte et de fenêtres. `main.cpp` projette la scène depuis les deux poses NKXR avec NkRenderer. `xr_diagnostic.cpp` vérifie les poses sans fenêtre ni GPU. Compiler depuis le fichier `Atelier.jenga` à la racine.

Les règles du parcours et la sauvegarde sont dans `src/interaction/`. Les dimensions de la pièce sont documentées dans `docs/PIECE.md`.
