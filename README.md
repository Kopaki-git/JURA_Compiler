Projet de compilateur : un **lexer** (codé en entier) et un **parser** (Bison) pour un langage de test (.jura). Le dépôt inclut le code source, les tests unitaires pour le lexer et des cas de tests pour le parser (valides et erronés).

---

## Auteurs
Projet réaliser par Simon Cadenne, Clément Persianni, Lucas Tabary, Dorian Geneste

## 🔧 Prérequis

**Dépendances système (exemples d'installation)**

- Outils de compilation : `build-essential` / `base-devel` / `@development-tools` (contient `gcc`, `make`, etc.)
- `bison` (génération du parser)
- `graphviz` (optionnel — pour produire `ast.png` depuis `ast.dot`)

Commandes d'installation (exemples pour les distributions courantes) :

```bash
# Debian / Ubuntu
sudo apt update && sudo apt install -y build-essential bison graphviz

# Fedora
sudo dnf install -y @development-tools bison graphviz

# Arch Linux
sudo pacman -S --needed base-devel bison graphviz

# macOS (Homebrew)
brew install bison graphviz
# Si bison est keg-only sur macOS, ajoutez :
# export PATH="$(brew --prefix bison)/bin:$PATH"
```

Vérifier que tout est installé :

```bash
bison --version
gcc --version
make --version
dot -V   # pour graphviz (optionnel)
```

---

## ▶️ Compilation

```bash
# compilation (génère les binaires `lexer` et `parser`)
make clean && make all

# nettoyage
make clean

# reconstruction complète
make rebuild
```

Les binaires produits : `./lexer` (affiche les tokens) et `./parser` (vérifie la syntaxe des fichiers `.jura`). Les fichiers objets et les fichiers générés par Bison sont placés dans `build/`.

---

## ▶️ Exécution

- Lancer le lexer sur un fichier de test :

```bash
./lexer test/lexer/test_lexical.txt > actual_results.txt
```

- Lancer le parser sur un fichier source :

```bash
./parser test/bison/test_01_minimal.jura
# Sortie attendue: "Parse OK" ou message d'erreur
```

- Lancer toute la suite de tests (lexer + parser) :

```bash
./start_test.sh
```

Le script `start_test.sh` compile le projet, exécute les tests lexer (compare avec `test/lexer/expected_results.txt`) et exécute les tests du parser dans `test/bison` et `test/bison_errors` en affichant un résumé.

---

## 🗂️ Structure du projet (sélection)

- `src/` : fichiers C
- `include/` : en-têtes .h
- `build/` : objets et fichiers générés
- `test/lexer/` : tests du lexer (`test_lexical.txt`, `expected_results.txt`)
- `test/bison/` : programmes `.jura` valides
- `test/bison_errors/` : programmes `.jura` contenant des erreurs attendues
- `start_test.sh` : script d'exécution des tests
- `Makefile` : règles de compilation

---
