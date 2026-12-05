# Évaluation OpenGL 2026 : sujet 1, poissons dans un aquarium

Projet, à rendre le 04/12/2026.
Auteur : **Daouda TIMERA**, M2 TSI GEODATA 2026/27.

## Ce que fait le programme

Un aquarium (un pavé de 100 × 60 × 50) contient 40 poissons et 3 prédateurs qui nagent en temps réel.
On voit le sol, le fond, les murs gauche et droit, et la surface de l'eau. Le mur avant et le haut ne sont pas
affichés, pour pouvoir regarder dedans. Au fond de l'aquarium, il y a des algues et des rochers, et derrière
l'aquarium un décor de pièce (`textures/fond_salon.jpg`).

### Commandes
| Touche | Action |
|---|---|
| Clic gauche + souris | tourner la caméra (mode libre) |
| Flèches, W A S D, espace, shift | se déplacer (mode libre) |
| Ctrl | caméra libre / suivi d'un poisson |
| N | en mode suivi, changer de poisson |
| Échap | quitter |

## Comment ça marche

- **`Poisson`** : un poisson a une position et une direction (vecteur de norme 1). À chaque tour, il évite d'abord les murs,
  puis les obstacles, puis les poissons trop proches, et sinon il aligne sa direction sur celle des poissons voisins, puis il avance.
  Les murs sont évités en tenant compte de la longueur du corps du poisson, pour que le nez ne traverse pas la paroi.
- **`Predateur`** : même principe, avec la poursuite d'un poisson proche à la place de l'alignement.
- **`Aquarium`** : contient la liste des poissons, des prédateurs et des obstacles. `update()` fait avancer tout le monde,
  puis supprime les poissons mangés (un prédateur ne mange que des poissons, jamais un autre prédateur).
- **Affichage** (`main.cpp`) : les shaders, les textures et les objets viennent du TP6 (`Object`, `Renderer`, `Shader`, `Texture`...).
  Pour chaque poisson, on construit une matrice (position, orientation selon la direction, taille) et on dessine l'objet « poisson ».
- **Caméra** : `NavigationControls` (mode libre) et `SuiviPoissonControls` (mode suivi) sont deux contrôles que `main.cpp` échange avec la touche Ctrl.
  En mode suivi, la caméra est placée au niveau du poisson suivi et orientée comme lui.

Dossiers : `shaders/` (shaders), `textures/` (images), `stb_image/` (chargement des images), `third_party/` (GLFW, GLEW et GLM, si présent).

## Compiler et lancer

Le projet utilise CMake, OpenGL 3.3, GLFW, GLEW et GLM.

### Linux
```bash
sudo apt install build-essential cmake libglfw3-dev libglew-dev libglm-dev
cmake -S . -B build
cmake --build build
./build/Aquarium
```
Si le dossier `third_party/` (GLFW, GLEW et GLM) est présent dans le projet, il est utilisé à la place des paquets du système.

### Windows avec Qt Creator (kit MinGW 64 bits)
1. Mettre GLFW, GLEW (le fichier `glew.c` et le dossier `include`) et GLM dans un dossier `third_party/` à côté de `CMakeLists.txt`
   (sinon le `CMakeLists.txt` cherche dans `C:/Users/timer/third_party`).
2. Ouvrir `CMakeLists.txt` dans Qt Creator, choisir le kit « Desktop Qt ... MinGW 64-bit », puis « Configurer le projet ».
3. Compiler et lancer.

### Windows en ligne de commande (MinGW)
```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build\Aquarium.exe
```

## Utilisation de l'IA

J'ai utilisé l'IA Claude (Anthropic) pendant ce projet. Claude m'a aidé à comprendre le fonctionnement d'OpenGL et de la
compilation sous Windows sur mon PC personnel (Qt Creator et MinGW). Il m'a aidé à améliorer mon code et à corriger mes erreurs (compilation, chemins de fichiers,
comportement des prédateurs, évitement des murs et des obstacles). J'ai adapté le `CMakeLists.txt` à mon installation, compilé
et testé le programme sous Windows.

---
**Daouda TIMERA**, M2 TSI GEODATA 2026/27
