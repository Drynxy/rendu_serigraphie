# VR-14 — Atelier de sérigraphie

Une personne en formation prépare, encre, sèche puis contrôle un tee-shirt dans une pièce mesurée à l'échelle 1. Le simulateur Nkentseu affiche une vue par œil. Les dimensions relevées et les hypothèses de placement figurent dans [le plan](docs/PIECE.md).

## Construire et lancer sous Windows x64

- Jenga 2.12.1 a servi au développement. Les exemples utilisent `py -m Jenga`.
- Utiliser la chaîne LLVM-MinGW **Clang 18.1.8, x86_64, UCRT/libc++** compatible avec le kit. Mettre son dossier `bin` dans le PATH du terminal. Confirmer avec `clang++ --version`.
- Le kit complet [R3D](https://github.com/Rihen-Universe/Nkentseu/tree/main/scripts/kits/R3D), version 1.1.0 ou supérieure avec NKXR, NKRenderer, NKRHI et NKAudio, va dans `Kits/R3D`. On peut aussi définir `VR14_R3D` sur son dossier. R3D embarque NKXR. Un autre kit NKXR n'est pas chargé dans ce cas.
- Pour le diagnostic sans GPU, extraire **NKXR 1.0.0** dans `Kits/NKXR`, ou définir `VR14_NKXR` sur le dossier contenant `NKXR.jenga`. Les deux distributions et les sorties locales sont ignorées par Git.

Depuis la racine du dépôt.

```powershell
py -m Jenga info --no-daemon
py -m Jenga build --target AtelierTests --config Debug --no-daemon
& .\Build\Bin\Debug-Windows\AtelierTests\AtelierTests.exe
py -m Jenga build --target XRDiagnostic --config Debug --no-daemon
& .\Build\Bin\Debug-Windows\XRDiagnostic\XRDiagnostic.exe
py -m Jenga build --target AtelierSerigraphie --config Debug --no-daemon
& .\Build\Bin\Debug-Windows\AtelierSerigraphie\AtelierSerigraphie.exe
```

`AtelierSerigraphie` est exposée quand R3D est chargé. `XRDiagnostic` vérifie le cycle de session et l'écart des poses en simulateur, sans afficher d'images. Le dossier `data/` doit être accessible depuis le répertoire de lancement de l'application.

`py scripts/verifier_windows.py --clang-bin <dossier bin>` compile et exécute les deux contrôles. Ajouter `--avec-rendu` pour tester 120 images dans le simulateur graphique avec R3D.

## Fichiers des objets

`data/atelier.txt` liste les cinq objets. Chaque fichier `data/objets/*.objet` décrit un modèle : son nom, sa position dans la pièce et ses volumes. Chaque volume donne trois coordonnées relatives au centre de l’objet, puis trois dimensions, en mètres.

## Faire un essai

La dernière ligne du panneau indique la prochaine action. Avec le tee-shirt en main, elle propose une touche de déplacement (6 à 9), puis la touche de validation (F1 à F4) une fois à portée. En cas de refus, un message sur fond rouge explique le problème pendant trois secondes, puis la consigne revient. Une nouvelle sélection ou un déplacement vers un poste peut l’effacer plus tôt.

Pour tester un refus d’ordre, prendre le tee-shirt avec **E**, rejoindre l’encrage avec **7** et appuyer sur **F2** avant la préparation. Le panneau doit rappeler la préparation, conserver **0/4** et ajouter une erreur. Rejoindre ensuite la préparation avec **6** et valider avec **F1**.

À l’entrée, regarder le mur du fond au-dessus des postes. Le panneau affiche le nombre d’étapes terminées sur quatre, le temps écoulé et les erreurs d’ordre. Les lignes suivent l’ordre de `data/atelier.txt`. Le vert indique « OK », l’orange désigne le poste actif et le gris les postes en attente. La dernière ligne affiche le retour de l’atelier.

Pour vérifier la progression, sauvegarder avec **F5** pendant le séchage, puis recharger avec **F9**. Le compteur doit rester à **2/4** pendant le décompte, passer à **3/4** à la fin du séchage et atteindre **4/4** après le contrôle. **F10** ramène le panneau à **0/4**.

Avec la rangée de chiffres du clavier, appuyer sur **6** pour rejoindre la préparation, **7** pour l’encrage, **8** pour le séchage, **9** pour le contrôle et **0** pour revenir à l’entrée. On arrive à 80 cm du centre du poste, sans rotation automatique. Regarder vers le poste avec la souris si nécessaire. Le déplacement conserve l’objet en main. Les touches F1 à F4 restent nécessaires pour effectuer les étapes.

- Se déplacer avec les commandes du simulateur NKXR, notamment WASD ou ZQSD, et regarder avec la souris selon la capture de la fenêtre.
- Touches **1 à 5** pour sélectionner un objet, **E** pour saisir à portée. Appuyer à nouveau sur **E** pour poser l’objet devant soi, au sol ou sur un poste si sa base tient sur le plateau. Le tee-shirt est le premier objet.
- S'approcher du poste avec le tee-shirt en main. **F1** préparation, **F2** encrage, **F3** séchage, **F4** contrôle. Le panneau désigne l'étape attendue. Chaque étape réussie change la couleur du tee-shirt. Attendre le signal sonore avant de reprendre le tee-shirt au séchoir.
- **F5** sauvegarde, **F9** recharge, **F10** recommence, **Échap** quitte. L'essai terminé ajoute ses erreurs d'ordre et sa durée dans `essais-vr14.csv`. Le fichier de sauvegarde garde aussi les cinq positions et le temps de séchage restant.

`--ipd 64` sélectionne l'écart interpupillaire en millimètres et `--sans-prediction` échantillonne la pose au temps courant. `--images 120` termine automatiquement après 120 images affichées. `NK_GFX_BACKEND` demande une API graphique au moteur. Vérifier le backend effectivement affiché dans le journal. Voir [les mesures](MESURES.md) pour le protocole.

La vue stéréo est un aperçu côte à côte dans le simulateur. La composition d'une couche de projection XR avec images GPU distinctes reste à valider. La position exacte des ouvertures et la géométrie de la poutre restent à relever. L'énoncé et les exigences de rendu sont conservés dans [les consignes VR-14](docs/consignes-vr14.md).
