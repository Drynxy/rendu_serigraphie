Le sujet de ton équipe : VR-14, L'atelier de sérigraphie et l'ordre des étapes

Pour qui : la personne qui tient un petit atelier de sérigraphie (impression sur tee-shirts) et forme chaque année des stagiaires. Ce que ça fait : la personne en stage fait passer un tee-shirt par les postes de l'atelier, dans l'ordre : préparation, encrage, séchage, contrôle. Un poste refuse le tee-shirt arrivé trop tôt, et le panneau dit pourquoi. Ce qui est propre à ce sujet :

les étapes et leur ordre lus dans un fichier, et l'étape en cours affichée au-dessus du poste ;
le tee-shirt qui change d'aspect à chaque étape réussie ;
un minuteur de séchage, et un son placé au séchoir quand il est fini ;
le nombre d'erreurs d'ordre et le temps total enregistrés à chaque essai. Le point difficile : une suite d'étapes qui reste juste quand on enregistre au milieu, puis qu'on recharge. Pour un trinôme : la deuxième tête, pour la personne qui forme et peut bloquer un poste pour simuler une panne.



Projet de décembre en réalité virtuelle (VR) : une pièce réelle, rebâtie au mètre
ANI-IA-4087, ANI-PJ-4067 et ANI-IA-5089. Projet en binôme, du lundi 30 novembre 2026 au dimanche 10 janvier 2027. Le tronc est commun aux trois classes ; PJ-4067 et IA-5089 ont chacune une partie en plus, plus bas.

La finalité
Avec ton binôme, tu rebâtis en réalité virtuelle, à l'échelle 1, une pièce réelle que ton équipe mesure elle-même au mètre ruban : une salle de classe, un atelier, une boutique, une chambre. Elle sert à une personne réelle, hors de la classe, pour un usage dit en une phrase : visiter avant de venir, apprendre où sont les choses, essayer un réaménagement. En fin de projet, cette personne l'essaie, sans avoir jamais mis de casque.

Ce que le projet vérifie : toute la boucle d'une application VR sur NKXR, mesurée de bout en bout. Des mètres justes, deux yeux justes, une cadence connue, des actions sur les objets, une image soumise sans erreur ; puis le déplacement, une interface placée dans l'espace, un son placé, une pièce qui se garde, et une livraison.

Ton sujet
Chaque équipe reçoit son propre sujet : deux équipes n'ont jamais le même. La liste des sujets proposés à ta classe s'ouvre sur la page Projets du portail le mardi 1er décembre à 0 h, chacun avec son code.

Du mardi 1er décembre à 0 h au mercredi 2 décembre à 12 h, ton équipe choisit son sujet sur la page Projets, avec le bouton Choisir ce sujet. La première équipe qui le choisit l'obtient, et un sujet pris n'est plus proposé aux autres. Jusqu'au mercredi midi, ton équipe peut encore passer à un sujet libre.
Le sujet se prend dans cette liste, et seulement là : une équipe ne propose jamais son propre sujet.
Après le mercredi 2 décembre à 12 h, le formateur attribue un sujet restant à chaque équipe qui n'en a pas.
Ton sujet dit ce que fait ton projet. Tout ce qui suit (le minimum, les jalons, la note, le suivi, les règles) vaut pour tous.
Ce que ton équipe choisit, dans son sujet
La pièce, que ton équipe mesure et photographie elle-même. Deux équipes ne rebâtissent pas la même pièce.
La personne servie et son usage.
Le mode de déplacement, argumenté dans DECISIONS.md (le confort compte autant que la vitesse).
Les outils
Le kit Canvas de Nkentseu (fenêtre, dessin 2D, interface, son et réseau) est ouvert à toute équipe qui veut s'en servir, quels que soient le niveau et la filière, en plus des outils de ce projet.
C++ sur Nkentseu, par les kits publiés, construits par Jenga : NKXR, NKRenderer et NKRHI, NKAudio, et NKNetwork pour PJ-4067. La version de chaque kit est écrite dans le README.
Aucun autre moteur. Pas de bibliothèque standard là où le moteur a l'équivalent.
Le simulateur est exigé : tout fonctionne dans le simulateur, sans casque. Un casque est une extension, et aucun jalon n'en dépend.
Le minimum exigé (les trois classes)
docs/PIECE.md : le plan coté (au moins dix cotes), les photos prises par l'équipe, la personne servie et l'usage. La scène reproduit les cotes à 2 cm près, et un mètre virtuel posé dans la scène le montre.
La tête et les deux yeux : écart interpupillaire réglable, projection propre à chaque œil, dans le simulateur.
La cadence : le temps d'image mesuré, et la prédiction de pose active puis inactive, comparées.
Au moins cinq meubles ou objets chargés depuis des fichiers, qu'on saisit, pose et déplace : on réaménage la pièce.
Un mode de déplacement.
Un panneau lisible dans l'espace, qui dit à la personne servie quoi faire ; un son placé dans la pièce.
La pièce se garde : l'arrangement s'enregistre et se recharge.
Une image soumise sans erreur de validation au journal ; la même application sur deux backends, par un simple changement de donnée.
Le paquet livré, pour le simulateur sous Windows au minimum.
En plus, pour ANI-PJ-4067
Une deuxième tête dans la pièce, par NKNetwork : un guide et la personne servie, sur deux machines, positions synchronisées, latence mesurée.

En plus, pour ANI-IA-5089
Une étude mesurée : deux modes de déplacement comparés sur une même tâche chronométrée, avec au moins cinq personnes testées. Le protocole est écrit et commité avant la première passation ; les résultats bruts sont dans le dépôt ; l'analyse fait 4 pages (docs/ETUDE.md).

Extensions possibles
La deuxième tête, pour ANI-IA-4087 et ANI-IA-5089.
Le casque réel, si ton équipe en a un.
Un second mode de déplacement.
Le son réel de la pièce, enregistré par l'équipe et placé.
Ce que tu livres
Le dépôt GitHub public de l'équipe :

README.md               le but en trois lignes, construire, lancer, la version du kit, le lien de la vidéo
EQUIPE.md               les modules et leur responsable, arrêtés en S1
DECISIONS.md            au moins une décision par semaine : le problème, deux options, le choix, la raison
MESURES.md              chaque chiffre avec sa machine, sa méthode et sa date
CREDITS.md              tout ce que l'équipe n'a pas fait elle-même, avec sa source
RAPPORT.md              6 pages : ce qui marche, ce qui ne marche pas, les mesures, la part de chaque membre
journal/<matricule>.md  ton journal de bord
docs/PIECE.md
docs/ESSAI.md           l'essai de la personne servie
docs/ETUDE.md           pour ANI-IA-5089
src/piece/
src/interaction/
src/interface/
src/reseau/             pour ANI-PJ-4067
Ton journal de bord, écrit et commité par toi, une entrée par semaine : ce que tu as fait (avec tes commits), ce qui a résisté, ce que tu as mesuré, ce que tu fais ensuite.
La release v1.0 avec le paquet.
Une vidéo de 3 à 5 minutes : elle commence par git log -1 dans un terminal, montre la pièce dans le simulateur, puis l'essai de la personne servie (filmé avec son accord) ; chaque membre présente sa part de vive voix.
Les photos et la vidéo lourdes vont dans la release, jamais dans l'historique. Le kit ne se recopie pas dans le dépôt.
Les six jalons
Ce qui doit être visible dans les commits à la fin de chaque semaine :

S1, du lundi 30 novembre au dimanche 6 décembre. PIECE.md (cotes, photos, personne servie) ; la pièce vide aux cotes, la tête et les deux yeux dans le simulateur ; le temps d'image mesuré par chaque membre sur sa machine.
S2, du lundi 7 au dimanche 13 décembre. Cinq objets chargés, saisis et posés ; le déplacement. IA-5089 : le protocole de l'étude.
S3, du lundi 14 au dimanche 20 décembre. Le panneau lisible et le son placé.
S4, du lundi 21 au dimanche 27 décembre, jalon léger. Le coût de la stéréo mesuré, et une optimisation mesurée avant et après. PJ-4067 : deux instances, deux têtes qui se voient.
S5, du lundi 28 décembre au dimanche 3 janvier, jalon léger. La pièce se garde et se recharge. PJ-4067 : deux machines, latence mesurée. IA-5089 : la passation des cinq personnes.
S6, du lundi 4 au dimanche 10 janvier. Le paquet, l'essai de la personne servie et ESSAI.md, la vidéo, le rapport (et l'étude pour IA-5089), l'étiquette v1.0.
La note sur 20
Jalons : 12 points, soit 60 %. Six jalons de 2 points. Ta note de jalon est personnelle : 2 si l'objectif de la semaine est atteint et que ta part se voit dans tes commits, 1 si c'est partiel, 0 sinon.
Rendu final avec soutenance : 8 points, soit 40 %. La pièce, juste et utilisable par la personne servie : 3. La boucle VR correcte et mesurée (yeux, cadence, image soumise, deux backends) : 2. Les mesures et le rapport (et l'étude pour IA-5089) : 1. La soutenance : 2.
Le suivi, chaque semaine
La plateforme relève chaque nuit les commits de ton dépôt et les rattache à chaque membre par ses adresses de commit.

Chaque semaine, chaque membre pousse au moins un commit utile : au moins dix lignes de code ou de document qui font avancer le projet. Sans commit utile d'un membre dans la semaine, ce membre a zéro à ce jalon, quel que soit le travail du reste de l'équipe.
Une semaine va du lundi 0 h au dimanche 23 h 59, heure de Douala. Le relevé date un commit du jour où il le voit : pousse au plus tard le samedi soir pour ne rien risquer.
Un commit qui ne porte aucune de tes adresses déclarées ne compte pour personne.
Une semaine où tu n'as commité que ton journal vaut au plus 1 point sur 2.
Le formateur vérifie chaque jalon dans les commits de la semaine : ce qui n'est pas poussé n'existe pas encore. Un très gros dépôt d'un coup, un historique réécrit ou des dates arrangées lui sont signalés.
Les meilleurs projets, montrés au public
Les meilleurs projets de chaque classe seront publiés sur le site de Rihen, dans la rubrique Formations, et sur ses réseaux (YouTube, LinkedIn, TikTok) : la vidéo de l'équipe, où chaque membre présente son savoir-faire, le lien du dépôt et ce que le projet apporte à la personne servie. C'est une vitrine pour toi, devant de futurs employeurs et de futurs clients : soigne ta part. Rien n'est publié sans l'accord écrit de chaque membre de l'équipe.

Fermeture et soutenance
Le projet ferme le dimanche 10 janvier 2027 à 23 h 59, heure de Douala. Ce qui arrive après ne compte pas.
La soutenance a lieu plus tard ; sa date sera annoncée. Chaque membre y passe une dizaine de minutes : tu lances le build livré, tu fais sur place une modification demandée dans ton propre module, et tu réponds à deux questions sur tes propres commits.
Former ton binôme
Sur le portail, ouvre la page Projets. Donne le matricule de la personne avec qui tu veux travailler, puis clique sur Inviter ; elle confirme de son côté. À faire avant le lundi 30 novembre à 23 h. Ensuite, le formateur forme les équipes qui manquent ; si l'effectif de la classe est impair, une équipe a trois membres.

Puis, sur la même page :

l'équipe déclare son dépôt GitHub (le compte qui le possède et son nom). Le dépôt est public : sinon, la plateforme ne peut pas le lire ;
chaque membre déclare ses adresses de commit, celles avec lesquelles tu signes tes commits (git config user.email). Ton binôme ne les voit pas.
Ce qui est interdit, et ce qui est permis
Copier le travail d'une autre équipe, ou lui prêter le tien.
Faire écrire ton travail par une autre personne ou par un outil sans le dire. Tout ce que l'équipe n'a pas fait elle-même (code, image, son, texte, y compris ce qu'un outil a produit) est déclaré dans CREDITS.md, avec sa source. Ce qui est déclaré n'est pas une faute ; la note porte sur ce que l'équipe a fait elle-même.
Inventer ou emprunter une mesure, une capture ou un résultat.
Les règles sont celles des exercices de la plateforme. Une première copie vaut un avertissement, avec ses preuves ; une copie établie vaut la même décision à l'équipe qui prend et à celle qui prête. Une mesure, une capture ou une sortie inventée, ou prise chez une autre équipe, vaut zéro au rendu concerné, dès la première fois. Au troisième avertissement, les rendus qui en portent un valent zéro.

Un doute sur ce qui est permis ? Pose la question au formateur avant : une question ne coûte rien.