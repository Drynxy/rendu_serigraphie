# Mesures VR-14

## S3 — essai automatisé du panneau et du son, 20 décembre 2026

Windows x64, Debug, DirectX 12, prédiction active. Codex a piloté la fenêtre du simulateur par messages clavier, avec une copie des données et une sauvegarde isolée. Cet essai technique ne remplace pas la séance avec la personne servie.

| Essai | Durée du parcours (CSV) | Erreurs d’ordre | Images | Moyenne par image | Échecs EndFrame |
|---|---:|---:|---:|---:|---:|
| Avant correction, avec captures | 16,963 s | 1 | 1 117 | 34,747 ms | 0 |
| Après correction, avec captures et attente à la fermeture | 17,916 s | 1 | 1 173 | 88,553 ms | 0 |
| Après correction, lancement limité à 120 images | — | — | 120 | 16,610 ms | 0 |

Le CSV chronomètre l’exercice. La moyenne par image couvre toute la session graphique. Le dernier parcours a dépassé le délai de fermeture du script (65 s). Le journal confirme ensuite l’arrêt du moteur graphique. Les captures et l’attente empêchent d’attribuer l’écart de cadence à la correction du panneau.

### Premier parcours avec captures

1. Revenir à l’entrée avec **0**, saisir le tee-shirt avec **E**, puis essayer **7, F2**. Le refus rouge demande la préparation. Le compteur enregistre une seule erreur.
2. Valider la préparation et l’encrage, puis lancer le séchage. **F5** conserve 7,566 s de séchage. **E** refuse la reprise du tee-shirt. Après **F9**, les deux vues montrent 2/4 et 4,8 s restantes sur la capture, puis 3/4 à la fin du décompte.
3. Reprendre le tee-shirt et valider le contrôle. Les deux vues affichent 4/4. Le CSV de test contient une erreur et 16,963 s. **F10** rétablit 0/4 et zéro erreur.

Le premier lancement sans retour à l’entrée avait laissé le tee-shirt hors de portée.

### Comparaison des captures et du signal

**Avant correction.** Depuis l’entrée, le texte était trop haut dans les deux vues. Des séparateurs traversaient les lettres et le fond orange semblait associé à la ligne suivante. Près des postes, le haut du panneau sortait du champ de vision en regardant droit devant.

**Après correction.** Dans les captures stéréo du 20 décembre, les six lignes sont visibles à l’entrée et aux quatre postes en regardant droit devant. Le texte est centré sur les fonds colorés, y compris pendant le refus et le séchage. Le contrôle affiche 4/4, puis F10 rétablit 0/4 et zéro erreur. Le lancement séparé de 120 images sous DirectX 12 a donné 16,610 ms par image en moyenne et zéro échec EndFrame. Après rechargement, le vumètre de la session a détecté un seul groupe de pics entre 6,76 et 7,41 s sur 465 relevés en dix secondes.

**Son.** Lors d’un autre passage, après rechargement et retour à l’entrée, le vumètre Windows de la session du simulateur a fourni 405 relevés en 10 s. Un seul groupe de pics a dépassé 0,001, entre 6,67 et 7,41 s après le début du relevé, avec un maximum de 0,0932. Seuil de séparation entre groupes de 0,20 s. Le diagnostic de mixage a reproduit les valeurs ci-dessous. La perception au casque reste à tester.

## Signal du séchoir — 20 décembre 2026

Le diagnostic `--test-son` du build Debug utilise le signal mono de l’atelier et le mixage stéréo de NKAudio. Chaque valeur est la somme des carrés des échantillons du canal sur 48 128 images audio. Ces valeurs mesurent le signal numérique, pas le niveau acoustique au casque.

| Position de la tête en mètres (x, y, z) | Regard | Énergie gauche | Énergie droite |
|---|---|---:|---:|
| (3,10 / 1,65 / −2,65) | Fond | 413,89 | 413,89 |
| (3,10 / 1,65 / −0,30) | Fond | 57,30 | 57,30 |
| (1,60 / 1,65 / −2,65) | Fond | 20,20 | 319,12 |
| (1,60 / 1,65 / −2,65) | Entrée | 338,78 | 0,00 |

Le signal s’atténue en reculant. À gauche du séchoir, le canal dominant passe de droite à gauche après un demi-tour. L’écoute en situation reste à vérifier.

## Cadence du simulateur

Compiler en Debug ou Release et garder la même configuration pour tout le relevé. Exécuter la même scène deux fois par backend, avec le même IPD et la même pose. Une première exécution peut servir à chauffer les caches. Vérifier que le journal confirme le backend demandé et que `echecs_EndFrame` vaut zéro.

```powershell
$env:NK_GFX_BACKEND = 'opengl'
& .\Build\Bin\Debug-Windows\AtelierSerigraphie\AtelierSerigraphie.exe --images 300 --ipd 64
& .\Build\Bin\Debug-Windows\AtelierSerigraphie\AtelierSerigraphie.exe --images 300 --ipd 64 --sans-prediction
```

Reprendre avec un deuxième backend disponible. La valeur `moyenne_ms` englobe la boucle du simulateur et la présentation des images. C'est un relevé de cadence de bout en bout. Il faut un protocole distinct pour mesurer le coût GPU de la stéréo et l'effet d'une optimisation.

| Machine et date | Build | Backend demandé / obtenu | Prédiction | Images | Moyenne (ms) | Validation |
|---|---|---|---|---:|---:|---|
| PC de développement Windows x64, 13/12/2026 | Debug | OpenGL / OpenGL | Active | 30 | 16,538 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | OpenGL / OpenGL | Inactive | 30 | 16,394 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | DirectX 11 / DirectX 11 | Active | 30 | 63,802 | 0 échec EndFrame |
| PC de développement Windows x64, 13/12/2026 | Debug | DirectX 11 / DirectX 11 | Inactive | 30 | 52,954 | 0 échec EndFrame |

Relevés courts effectués sur le ZIP extrait dans un dossier temporaire, avec un IPD de 64 mm. Répéter avec davantage d'images et plusieurs essais pour tirer une conclusion sur la cadence.

## Cotes

Mesures au mètre ruban et emplacement des photos dans [le plan](docs/PIECE.md). Les tests de géométrie vérifient les axes et les dimensions des ouvertures générées. L'écart visuel dans le simulateur est à contrôler avec la règle de 1 m.

## Relevé d'atelier conservé

Le relevé initial de **10 s** concernait le temps d'exposition de sérigraphie. Il est distinct du temps d'image de l'application VR.

## S3 — Distance de lecture à l’entrée

Je choisis le point de départ (touche 0), face au mur du fond, car la personne doit pouvoir lire la première consigne avant de se déplacer. La distance perpendiculaire entre les yeux et le plan du panneau vaut **3,66 m** (z = −0,30 m et −3,96 m).

Sur le PC Windows x64 de développement, la capture du 20 décembre 2026 (Debug, DirectX 12, 1 278 × 712 px, fichier local Build/S3-ud2rqwjd/00.png) donne 539 px de largeur par panneau. Le F de F1 mesure **15 px dans chaque vue**, des lignes 200 à 214 incluses, en comptant les lignes où le canal vert du glyphe dépasse 170 sur 255.

À cette distance, la largeur projetée de 3,88 m tient dans chaque vue sans réduction. À échelle identique sur les deux axes, la hauteur apparente équivalente vaut 3,88 × 15 / 539 ≈ **10,8 cm**. La lettre occupe environ 41 % des 36,7 px de sa ligne, ce qui laisse une marge de part et d’autre des traits. Cette estimation concerne le rendu frontal à l’entrée. La taille s’adapte près des postes.

## S3 — Écoute à réaliser en stéréo

Lancer le séchage avec F3, puis rejoindre le poste 7 avant la fin du décompte. Regarder vers le mur du fond et sauvegarder avec F5. À la sonnerie, noter le côté perçu. Recharger avec F9, rester au même endroit et tourner la tête vers l’entrée avant la sonnerie. Noter de nouveau le côté perçu, le matériel et la date. Le mixage prévoit droite puis gauche. L’écoute personnelle reste à confirmer.

## S4 — Protocole proposé, mesures à réaliser

Garder la même machine, la même scène à l’entrée, la même pose, la même résolution par œil, le même backend, la même compilation et la même prédiction. Prévoir un mode mono qui dessine seulement le premier œil et un mode stéréo qui dessine les deux. Exclure les captures, les interactions et la fermeture du chronométrage.

1. Après 120 images de chauffe, chronométrer 1 000 images par essai. Alterner mono et stéréo sur cinq paires de passages. Conserver les résultats bruts datés et les erreurs EndFrame.
2. Séparer la durée CPU de préparation des vues et la durée totale par image, présentation comprise. Pour chaque indicateur, comparer les médianes des moyennes des essais. Surcoût en pourcentage = 100 × (stéréo − mono) / mono.
3. Tester une seule optimisation, par exemple préparer une fois par image les libellés communs aux deux yeux. Conserver la projection et le placement propres à chaque œil.
4. Répéter le protocole. Gain en stéréo en pourcentage = 100 × (avant − après) / avant. Vérifier la lisibilité, la progression, le son et les erreurs de présentation. Rapporter aussi un gain nul ou négatif.
