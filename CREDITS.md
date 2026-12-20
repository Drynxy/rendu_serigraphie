# Crédits et provenance

- Relevés, photos, choix de pièce et version initiale du programme : travail de l'équipe, consigné dans `docs/PIECE.md` et le journal.
- Références d'API et d'intégration : [Jenga](https://github.com/Rihen-Universe/Jenga) et [Nkentseu](https://github.com/Rihen-Universe/Nkentseu), notamment les exemples `MonProjetVR` et `NKXRDemo`. Les kits sont installés séparément, selon leur licence.
- La reprise du workspace, des sources C++, des tests et de cette documentation a été assistée par Codex avec le plugin local `jenga-nkentseu`. Le son de séchage est une synthèse générée pour le prototype.
- Le sujet et les exigences pédagogiques sont repris dans `docs/consignes-vr14.md`.

## Déplacement et suivi du 20 décembre

Free Code, le test des destinations et la documentation associée. Il a aussi aidé à reconstituer le journal de 23P012 à partir de Git et des relevés du simulateur.

Le test automatique vérifie les coordonnées d’arrivée et l’absence de déplacement vertical. La relecture personnelle du calcul et l’essai au clavier restent à documenter par le membre concerné.

## Semaine 3 — panneau de l’atelier

Codex (OpenAI) a généré la géométrie du panneau dans `src/interface/panneau.h`, son intégration au rendu par œil dans `src/piece/main.cpp` et les indications de vérification du README. Le texte utilise la police par défaut de NKRenderer.

Codex a également ajouté le calcul de la progression à partir de l’essai, l’affichage des quatre lignes et les tests de progression dans `tests/atelier_tests.cpp`.

Pour les indications contextuelles, Codex a intégré les consignes de prise, de déplacement et de validation, les messages temporaires de refus, les tests associés et le scénario de vérification du README.
