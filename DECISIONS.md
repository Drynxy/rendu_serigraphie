# Décisions techniques

| Problème | Options examinées | Choix et raison |
|---|---|---|
| Distribution des bibliothèques VR | Assembler le kit NKXR et un kit de rendu séparé, ou charger R3D | Un seul kit R3D pour l'application, afin de garder ensemble XR, rendu, audio et dépendances binaires. NKXR seul suffit au diagnostic de poses. |
| Déplacement dans le simulateur | Marche continue et téléportation par poste | La téléportation évite le défilement visuel pendant les trajets et conserve la direction du regard. À 80 cm du centre, le poste est à portée. Les commandes natives permettent les ajustements fins. Le confort reste à évaluer lors de l’essai. |
| Reprise du séchage | Sauver une échéance absolue ou la durée restante | Sauver la durée restante. L'exercice est mis en pause entre la sauvegarde et la reprise, et la fin du séchage est déclenchée une seule fois en mémoire. |
| Géométrie | Décrire chaque ouverture en coordonnées monde ou sur l'axe de son mur | Utiliser un repère local par mur. Cela permet de réutiliser la découpe et de tester les positions sur les murs latéraux. |
