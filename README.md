# 🐼 Pandatchi : un Tamagotchi sur ESP32

Un animal virtuel façon Tamagotchi développé en C++ (Arduino / PlatformIO) pour un **ESP32** et un **écran OLED SSD1306 128×64**, piloté par **3 boutons**. Il faut nourrir, laver, coucher et divertir le panda pour le garder en vie, et gagner des pièces en jouant à un Snake intégré pour acheter des soins.

<p align="center">
  <img src="docs/boitier-1.png" alt="Boîtier Pandatchi imprimé en 3D, vue de dessus" width="300">
  <img src="docs/boitier-2.png" alt="Boîtier Pandatchi imprimé en 3D, vue de face" width="300">
</p>

<p align="center">
  <img src="docs/panda-face.png" alt="Sprite du panda sur l'écran OLED" width="180">
  <img src="docs/panda-dodo.png" alt="Sprite du panda endormi" width="260">
</p>

Projet présenté en soutenance sous la forme d'un produit fictif : **« Pandatchi, votre compagnon interactif »**.

---

## 🎯 Contexte et objectifs

Le projet a été mené comme le lancement d'un produit par une petite entreprise fictive, répartie en trois équipes :

- **Équipe design** : modélisation 3D du boîtier, en tenant compte de l'esthétique et de l'ergonomie.
- **Équipe informatique** : programmation du produit.
- **Équipe marketing** : industrialisation et promotion du produit.

**Objectifs du produit**
- Relancer la mode du « Tamagotchi » en surfant sur la nostalgie et le style vintage.
- Proposer un Tamagotchi classique, mais avec des composants modernes.
- Un appareil facile à mettre à jour.

**Règles du jeu**
- Le joueur dispose de **3 vies**.
- Une vie est perdue lorsqu'un des besoins du Pandatchi tombe à zéro : **la faim, la santé, le sommeil ou l'affection**.
- Il peut racheter des vies à la boutique, et gagne de l'argent en réussissant le mini-jeu Snake.

---

## ✨ Fonctionnalités

- **Statistiques vitales** : faim, bonheur, santé, sommeil, avec 3 vies (affichées en cœurs) et une cagnotte de pièces.
- **Menu à 8 entrées**, navigable aux boutons :

| Entrée | Action |
|---|---|
| 🏠 Accueil | Retour à l'écran principal du panda |
| 🍽️ Cuisine | Choix parmi 6 aliments (carotte, frites, hamburger, donut, eau, bubble tea) avec animation « Miam ! » |
| 🚿 Douche | Animation de douche, restaure la santé |
| 🛏️ Dodo | Mode sommeil : plus le panda dort longtemps, plus il récupère |
| ❤️ Câlin | Animation d'affection, restaure le bonheur |
| 🛒 Boutique | Achat d'un médicament ou d'une vie supplémentaire (20 pièces) |
| 📊 Stats | Affichage des jauges (faim, santé, sommeil, amour, pièces) |
| 🎮 Jeu | Mini-jeu **Snake** : atteindre la taille maximale rapporte 20 pièces et déclenche une animation de confettis |

- **Notifications** à l'écran quand une jauge passe sous 20 (« I'm hungry =( », « I'm sad =( », etc.).
- **Dégradation au fil du temps** des statistiques, calculée avec `millis()`.
- **Système de vies et de mort** : si les vies tombent à 0 et que le panda n'a plus de quoi se soigner, la partie est perdue.
- **Tous les visuels sont dessinés en bitmap** (128×64 px) et stockés en mémoire flash (`PROGMEM`).

---

## 🧰 Matériel

| Composant | Détail |
|---|---|
| Microcontrôleur | ESP32 DevKit (`esp32dev`) |
| Écran | OLED SSD1306 128×64, interface I²C (adresse `0x3C`) |
| Boutons | 3 boutons poussoirs (gauche, milieu, droite) |
| Boîtier | Boîtier sur mesure imprimé en 3D (noir et rouge), avec une fenêtre pour l'écran et 3 boutons |
| Divers | Breadboard et fils Dupont |

### Câblage

| Élément | Broche ESP32 |
|---|---|
| OLED SDA | GPIO 21 (I²C par défaut) |
| OLED SCL | GPIO 22 (I²C par défaut) |
| OLED VCC / GND | 3V3 / GND |
| Bouton gauche | GPIO 17 → GND |
| Bouton milieu | GPIO 4 → GND |
| Bouton droit | GPIO 16 → GND |

Les boutons utilisent les résistances de pull-up internes (`INPUT_PULLUP`) : il suffit de relier chaque bouton entre sa broche et la masse.

> 📸 *Ajouter ici un schéma de câblage (Fritzing, Wokwi ou photo)* : `docs/wiring.png`

---

## 🎮 Commandes

| Bouton | Dans les menus | Dans le Snake |
|---|---|---|
| ◀ Gauche | Élément précédent | Tourner à gauche |
| ▶ Droite | Élément suivant | Tourner à droite |
| ● Milieu | Valider / ouvrir le menu depuis l'accueil | Demi-tour |

---

## 🛠️ Installation et utilisation

Le projet utilise [PlatformIO](https://platformio.org/) (extension VS Code ou CLI).

```bash
git clone <url-du-depot>
cd <nom-du-projet>

# Compiler
pio run

# Téléverser sur l'ESP32
pio run --target upload

# Moniteur série (9600 bauds)
pio device monitor -b 9600
```

### Configuration (`platformio.ini`)

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps =
    adafruit/Adafruit GFX Library@^1.11.9
    adafruit/Adafruit BusIO@^1.16.1
    adafruit/Adafruit SSD1306@^2.5.10
```

---

## 📁 Structure du projet

```
.
├── platformio.ini     # Configuration PlatformIO et dépendances
├── include/
│   └── frame.h        # Initialisation de l'écran + tous les bitmaps (PROGMEM)
└── src/
    └── main.cpp       # Logique du jeu : menus, statistiques, mini-jeu Snake
```

---

## 🧠 Aspects techniques

- **Machine à états** simple pilotée par des booléens (`homeOpened`, `menuOpened`, `foodOpened`, `shopOpened`, `gameOpened`, `isSleeping`) dans la boucle `loop()`.
- **Gestion du temps** avec `millis()` pour la décroissance des jauges et la durée du sommeil.
- **Mini-jeu Snake** sur une grille de cellules 4×4 px : déplacement du tableau de segments, détection de collision (murs et corps), placement aléatoire de la nourriture.
- **Gestion mémoire** : les images sont converties en tableaux d'octets (`PROGMEM`) et regroupées dans des tableaux de pointeurs (`menuFrame[]`, `foodFrame[]`, `showerFrame[]`, …) pour animer et naviguer facilement.
- **Bibliothèques** : Adafruit GFX, Adafruit BusIO, Adafruit SSD1306.

---

## 🧗 Difficultés rencontrées

- L'**assemblage et la soudure** des composants (ESP32, écran OLED, boutons) dans un boîtier compact.
- Le **dessin et l'impression 3D** du boîtier : prévoir la fenêtre de l'écran et l'emplacement des 3 boutons.

---

## 🚀 Améliorations futures

**Pistes produit**
- 📱 Une application mobile **« Mon Pandatchi »**.
- 🎨 Plusieurs designs de boîtier, dans différents coloris.
- 🔑 Un format mini avec porte-clés pour l'emporter partout.
- 🔄 Des mises à jour régulières, permettant d'acheter de nouveaux jeux ou personnages.

**Pistes techniques**
- Sauvegarde de l'état du panda en mémoire non volatile (NVS / `Preferences`) pour survivre à un redémarrage.
- Remplacer les `delay()` par une gestion non bloquante pour des animations plus fluides.
- Anti-rebond logiciel des boutons.
- Réinitialisation complète de la partie après la mort du panda.
- Ajout de sons (buzzer) et de nouveaux mini-jeux.
- Découpage du code en modules (`stats`, `menu`, `snake`, `display`).

---

## 👤 Auteur

**Nada Shaala** : étudiante en cybersécurité à Guardia Cybersecurity School.
Projet personnel réalisé avec un ESP32 pour découvrir la programmation embarquée.
