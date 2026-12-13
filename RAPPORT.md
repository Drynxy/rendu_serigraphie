# Rapport technique de l'atelier VR-14

## But et fonctionnement

La scène reprend les dimensions principales de la pièce réelle. La préparation, l'encrage, le séchage et le contrôle sont déclarés dans `data/atelier.txt`. Les cinq objets ont chacun une position et une taille. Le tee-shirt est le seul objet qui déclenche le parcours.

Chaque poste valide l'étape courante. Un poste incorrect signale la prochaine opération. Le séchage fait progresser le minuteur sans accepter le contrôle. L'apparence du tee-shirt représente l'avancement. La sauvegarde préserve les positions, les erreurs, le temps écoulé et la durée restante.

## Vérification

- `AtelierTests` vérifie le chargement des données, les refus, la fin du séchage, la reprise d'une sauvegarde et le repère des fenêtres.
- `XRDiagnostic` vérifie deux poses à écart interpupillaire connu et le cycle de frame sans rendu GPU.
- Les essais graphiques, mesures de cadence et observations de l'utilisateur doivent être consignés dans `MESURES.md` et `docs/ESSAI.md`.

## Points à compléter pour la livraison

- Relever les déports des ouvertures et la géométrie complète de la poutre.
- Confirmer deux backends, le rendu sur une machine propre, la composition d'une couche XR et le son de séchage.
- Documenter les contributions dans le journal de chacun et les éventuelles exigences de filière. Préparer le paquet et la vidéo après un essai réel.
