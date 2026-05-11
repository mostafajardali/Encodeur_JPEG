# État de l'encodeur JPEG

![Coverage](https://gitlab.ensimag.fr/formationc/projet/jpeg/2026/10_azouza_eljardam_eljouaio/badges/main/coverage.svg)

[Tableau de bord](https://formationc.pages.ensimag.fr/projet/jpeg/2026/10_azouza_eljardam_eljouaio)

# Notre encodeur JPEG à nous

Bienvenue sur la page d'accueil de _votre_ projet JPEG, un grand espace de liberté, sous le regard bienveillant de vos enseignants préférés.
Le sujet sera disponible dès lundi à l'adresse suivante : [https://formationc.pages.ensimag.fr/projet/jpeg/jpeg/](https://formationc.pages.ensimag.fr/projet/jpeg/jpeg/).

Vous pouvez reprendre cette page d'accueil comme bon vous semble, mais elle devra au moins comporter les infos suivantes **avant la fin de la première semaine** :

1. des informations sur le découpage des fonctionnalités du projet en modules, en spécifiant les données en entrée et sortie de chaque étape ;
2. (au moins) un dessin des structures de données de votre projet (format libre, ça peut être une photo d'un dessin manuscrit par exemple) ;
3. une répartition des tâches au sein de votre équipe de développement, comportant une estimation du temps consacré à chacune d'elle (là encore, format libre, du truc cracra fait à la main, au joli Gantt chart).

Rajouter **régulièrement** des informations sur l'avancement de votre projet est aussi **une très bonne idée** (prendre 10 min tous les trois chaque matin pour résumer ce qui a été fait la veille, établir un plan d'action pour la journée qui commence et reporter tout ça ici, par exemple).

# Proposition de CI pour les élèves

## Makefile
* Gère la génération de code : exécutable, debug  et tests
* Inclusion de sanitize par défaut (au détriment de Valgrind)
* Gère la couverture de code
* Intègre une cible pour lancer les tests en local
* Intègre une cible perf pour faire de l'analyse de performance

## Unity pour faire des tests unitaires
* Fonctionnement simplifié à l'extrême et ultra portable
* [Le guide de démarrage](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityGettingStartedGuide.md)
* [La liste des assertions possibles](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsReference.md)
* exemples fournis dans tests/test_\*.c : à vous d'en ajouter et de les complèter

## Pytest pour faire les tests d'intégrations
### Pourquoi ? 
Pytest, c'est un des framework de test python les plus utilisés. 

### Où
`tests/test_all.py`

### Contenu
* Intégration des tests unity pour avoir un résumé de tests uniformes 
* Vérification fonctionnelle organisée en catégorie ("cli","gris","couleur"..) pour vérifier que le programme fonctionne et produit un fichier comme il devrait en validant la qualité d'image générée selon 3 métriques 
	* SSIM : une métrique de proximité
	Comparaison réalisée par rapport à l'outil convert
	* PAE : une métrique (erreur absolu pic) pour détecter les pixels foireux
	* AE : une métrique complémentaire pour détecter les images foireuses (plus de 2% de pixels à plus de 10% de l'original).
	Pour info, `convert` reste en dessous de 0,1% sur cette métrique !
* test de performance sur les images "couleur" via callgrind et normalisation selon la métrique (instructions/pixel).
C'est une métrique imparfaite qui ne capturé ni l'ILP du processeur ni les défauts de cache. Mais dans un parc info hétérogène (intra-Ensimag et PC étudiant), le temps n'est pas une métrique de comparaison fiable. Inst/pixel est indépendant de la machine et invariant selon l'image.

* Test sur la mémoire  : pile, tas, sections importantes et RSS

### Fonctionnalités
* Génération d'une synthèse dans le terminal 
* Génération d'un xml pour une intégration dans la CI gitlab

## CI Gitlab
* Pipeline à 4 étages :
	* étage de compilation 
	* étage de vérif rapide (tests unitaires et CLI) pour éviter les tests inutiles
	* étage d'évaluation pour faire :
		* les tests d'intégration
		* la couverture de code
		* l'évaluation de performance
		* l'évaluation mémoire
	* étage de déploiement pour faire la page de résultats
* Syntèse des tests : visible depuis build:jobs ou en cliquant sur le résultat du job
* Intégration de la couverture de code :
	* Résumé et suivi visible dans build:jobs
	* Badge utilisable dans le README  : ![Coverage](https://gitlab.ensimag.fr/formationc/projet/jpeg/2026/10_azouza_eljardam_eljouaio/badges/main/coverage.svg)
	* Page de couverture consultable dans depuis le tableau de bord 
* Génération d'un [tableau de bord incluant les stats(qualité, performance) par scénario, les infos mémoires, un lien vers les rapports et le profilage de Biiiiiiig](https://formationc.pages.ensimag.fr/projet/jpeg/2026/10_azouza_eljardam_eljouaio)

# Liens utiles

- Bien former ses messages de commits : [https://www.conventionalcommits.org/en/v1.0.0/](https://www.conventionalcommits.org/en/v1.0.0/) ;
- Besoin de prendre l'air ? Le [Mont Rachais](https://fr.wikipedia.org/wiki/Mont_Rachais) est accessible à pieds depuis la salle E301 !
- Un peu juste sur le projet à quelques heures de la deadline ? Le [Montrachet](https://www.vinatis.com/achat-vin-puligny-montrachet) peut faire passer l'envie à vos profs de vous mettre une tôle !


## Pipeline général de l’encodeur JPEG

Le diagramme suivant présente l’architecture générale de notre encodeur JPEG. Le programme est organisé en plusieurs modules C, chacun responsable d’une étape précise de l’encodage : lecture de l’image, conversion en YCbCr, découpage en MCU, DCT, zigzag, quantification, codage Huffman, écriture du bitstream et génération des marqueurs JPEG.

![Pipeline de l’encodeur JPEG](Diagramme.drawio.png)

# Structures de Données 

| Nom de la Structure | Attributs | Utilité |
| :--- | :--- | :--- |
| `format_zigzag` | `Y[8][64]`, `Cb[4][64]`, `Cr[4][64]` | Stocke les blocs après le parcours en zigzag.|
| `RGB` | `uint8_t R, G, B` | Représentation classique d'un pixel en couleur.|
| `YCbCr` | `double Y, Cb, Cr` | Représentation d'un pixel après conversion de l'espace de couleur.|
| `Lecture` | `height`, `width`, `FILE* file`, `indice_debut` | Gère l'accès au fichier source et ses dimensions.|
| `Bande` | `width`, `height`, `YCbCr *pixels` | Gère une portion de l'image (bande) chargée en mémoire.|
| `HuffCode` | `uint16_t code`, `uint8_t length` | Paire code/longueur pour les tables de Huffman.|
| `echantillonage` | `h1, v1, h2, v2, h3, v3` | Facteurs de sous-échantillonnage de la chrominance (ex: 4:2:0).|
| `MCU` | `Y[8][8][8]`, `Cb[4][8][8]`, `Cr[4][8][8]` | Unité de Codage Minimale regroupant plusieurs blocs 8x8. |
| `CoeffDCT` | `Y[8]`, `Cb[4]`, `Cr[4]` | Stocke les coefficients (souvent DC) après transformation.|
| `bs` (Bitstream) | `FILE *file`, `uint8_t byte`, `int nb_bit` | Gère l'écriture ou la lecture au bit près dans le fichier.|
| `Options` | `fichier_entrant`, `fichier_resultat`, `progressive` | Paramètres passés via la ligne de commande.|

## Répartition des tâches

La répartition suivante présente les principales tâches du projet, les membres responsables de chaque partie, ainsi qu’une estimation du temps consacré à chaque module.

Au début du projet, nous avons choisi de développer une première version fonctionnelle de l’encodeur JPEG en mode séquentiel, sans gestion de l’échantillonnage. Cette version nous a permis de valider progressivement les principales étapes de l’encodage : lecture de l’image, conversion RGB vers YCbCr, découpage en blocs 8×8, DCT, quantification, zig-zag, codage Huffman, écriture du bitstream et génération du fichier JPEG final.

Une fois cette première chaîne d’encodage fonctionnelle et testée, nous avons commencé à enrichir et améliorer notre implémentation. Nous avons ajouté plusieurs options en ligne de commande : l’option `--outfile` pour choisir le nom du fichier JPEG généré, l’option `--sample` pour choisir les facteurs d’échantillonnage des composantes Y, Cb et Cr, l’option `--DCT` pour sélectionner l’une des trois versions de la DCT, et l’option `--progressive` pour encoder l’image en mode JPEG progressif au lieu du mode séquentiel classique.

Nous avons également travaillé sur l’optimisation de la DCT avec plusieurs versions : une première version simple, une deuxième version utilisant des tableaux de stockage pour éviter certains recalculs, puis une troisième version plus optimisée utilisant une méthode de type diviser pour régner. Enfin, nous avons ajouté la gestion de l’échantillonnage et du mode progressif afin de prendre en charge davantage de cas d’encodage.

| Tâche / module | Responsable(s) | Description | Temps estimé | Statut |
|---|---|---|---|---|
| Lecture PPM/PGM | Tous | Lecture du fichier image, récupération du type P5/P6, largeur, hauteur et pixels | 4 h | Terminé |
| Conversion RGB vers YCbCr | Tous | Conversion des images couleur PPM en composantes Y, Cb et Cr | 3 h | Terminé |
| Découpage en blocs 8×8 / MCU | Tous | Découpage de l’image en blocs 8×8, gestion des bords par duplication | 6 h | Terminé |
| DCT version 1 | Tous | Application de la transformée en cosinus discrète sur chaque bloc 8×8 | 6 h | Terminé |
| Quantification | Tous | Division des coefficients DCT par les tables de quantification | 3 h | Terminé |
| Zig-zag | Tous | Réorganisation des coefficients dans l’ordre zig-zag | 2 h | Terminé |
| Codage Huffman DC/AC | Tous | Codage différentiel DC, RLE des AC, génération des symboles Huffman | 8 h | Terminé |
| Bitstream | Tous | Écriture bit à bit dans le fichier JPEG et byte stuffing après 0xFF | 5 h | Terminé |
| Écriture des marqueurs JPEG | Tous | Écriture des sections JPEG : SOI, APP0, DQT, SOF0, DHT, SOS, EOI | 6 h | Terminé |
| DCT versions 2 et 3 | Tous | Optimisation de la DCT avec des tableaux de stockage, puis avec une méthode de type diviser pour régner | 6 h | Terminé |
| Gestion des options en ligne de commande | Tous | Ajout des options `--outfile`, `--sample`, `--DCT` et `--progressive` pour contrôler le fichier de sortie, l’échantillonnage, la version de DCT utilisée et le mode d’encodage | 4 h | Terminé |
| Gestion de l’échantillonnage | Tous | Gestion des facteurs d’échantillonnage h×v pour Y, Cb et Cr avec l’option `--sample` | 6 h | Terminé |
| Encodage progressif | Tous | Ajout du mode JPEG progressif permettant d’encoder les coefficients en plusieurs passages au lieu d’un encodage séquentiel classique | 8 h | Terminé |
| Tests unitaires et intégration | Tous | Tests avec images PGM/PPM, comparaison avec les sorties attendues, correction des erreurs CI | 10 h | Terminé |
| Documentation README | Tous | Explication du pipeline, schéma des structures de données, avancement du projet | 3 h | Terminé |