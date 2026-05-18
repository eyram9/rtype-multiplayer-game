# Track #3: Advanced Gameplay - Building a Fun and Complete Video Game

## Table des Matières

1. [Introduction](#introduction)
2. [Éléments de Gameplay pour les Joueurs](#éléments-de-gameplay-pour-les-joueurs)
   - [3 Monstres avec Patterns de Mouvement Variés](#3-monstres-avec-patterns-de-mouvement-variés)
   - [3 Niveaux avec Thèmes Différents](#3-niveaux-avec-thèmes-différents)
   - [3 Boss Légendaires](#3-boss-légendaires)
   - [3 Armes et Système de Combat](#3-armes-et-système-de-combat)
   - [3 Règles de Gameplay Configurables](#3-règles-de-gameplay-configurables)
   - [3 Éléments de Sound Design](#3-éléments-de-sound-design)
3. [Outils de Création de Contenu pour les Game Designers](#outils-de-création-de-contenu-pour-les-game-designers)
   - [Architecture d'Extensibilité Runtime](#architecture-dextensibilité-runtime)
   - [Formats Standards et Configuration JSON](#formats-standards-et-configuration-json)
   - [Système de Scripting Lua](#système-de-scripting-lua)
   - [Éditeurs de Contenu](#éditeurs-de-contenu)
   - [APIs et Documentation](#apis-et-documentation)
4. [Conclusion](#conclusion)

---

## Introduction

Cette documentation présente l'implémentation complète de la **Track #3: Advanced Gameplay** du projet R-Type. L'objectif de cette track est de transformer le prototype initial en un jeu complet, agréable à jouer pour les joueurs finaux ET facilement extensible pour les game designers.

Le projet répond à deux exigences principales :

1. **Pour les Joueurs** : Un gameplay riche avec de nombreux éléments variés (monstres, niveaux, boss, armes, règles, son)
2. **Pour les Game Designers** : Des outils et systèmes permettant d'ajouter facilement du nouveau contenu sans modifier le code C++

---

## Éléments de Gameplay pour les Joueurs

### 3 Monstres avec Patterns de Mouvement Variés

Le jeu implémente plusieurs types d'ennemis avec des patterns de mouvement uniques et variés, rendant chaque confrontation intéressante et imprévisible.

#### Types d'Ennemis Implémentés

**1. Ennemi Basic (BASIC)**
- **Pattern de mouvement** : Mouvement linéaire simple
- **Comportement** : Se déplace en ligne droite depuis le côté droit de l'écran
- **Utilisation** : Ennemis de base pour créer un flux constant de combat

**2. Ennemi Zigzag (ZIGZAG)**
- **Pattern de mouvement** : Mouvement en zigzag sinusoïdal
- **Comportement** : Oscille verticalement ou horizontalement selon son point d'apparition
- **Implémentation** : Utilise `std::sin()` pour créer un mouvement en zigzag fluide
- **Code de référence** :
```cpp
void EnemyMovementSystem::applyZigzagPattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy) {
    float zigzagOffset = std::sin(enemy.movementTimer * 5.0f) * 2.0f;
    // Adaptation selon le côté d'apparition
}
```

**3. Ennemi Wave (WAVE)**
- **Pattern de mouvement** : Mouvement en vague ondulatoire
- **Comportement** : Crée des vagues plus larges que le zigzag, plus prévisibles mais plus difficiles à éviter
- **Implémentation** : Utilise des fonctions sinusoïdales avec des paramètres différents
- **Code de référence** :
```cpp
void EnemyMovementSystem::applyWavePattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy) {
    float waveOffset = std::sin(enemy.movementTimer * 3.0f) * 4.0f;
    // Mouvement en vague fluide
}
```

**4. Ennemi Shooter (SHOOTER)**
- **Pattern de mouvement** : Combine mouvement et capacité de tir
- **Comportement** : Se déplace tout en tirant des projectiles vers le joueur
- **Utilisation** : Apparaît dans les niveaux avancés pour augmenter la difficulté

**5. Ennemi Big (BIG_ENEMY)**
- **Pattern de mouvement** : Mouvement lent mais imposant
- **Comportement** : Plus résistant, se déplace plus lentement mais bloque plus d'espace
- **Utilisation** : Crée des obstacles tactiques

#### Système de Patterns de Mouvement

Le système est conçu pour être extensible. Chaque ennemi peut avoir :
- **SpawnSide** : RIGHT, TOP, BOTTOM (point d'apparition)
- **MovementTimer** : Compteur pour les animations de mouvement
- **Paramètres configurables** : Amplitude, fréquence, vitesse

**Fichiers clés** :
- `engine/include/ecs/components/Enemy.hpp` : Définition des types d'ennemis
- `engine/src/ecs/systems/EnemyMovementSystem.cpp` : Logique de mouvement

---

### 3 Niveaux avec Thèmes Différents

Le jeu propose 3 niveaux complets avec des thèmes visuels, des mécaniques de gameplay et des progressions uniques.

#### Niveau 1 : Space Corridor
- **Thème** : Couloir spatial classique
- **Background** : `assets/textures/back1.jpg`
- **Musique** : `assets/music/game-background-sound-342336.ogg`
- **Caractéristiques** :
  - Introduction progressive des ennemis
  - Boss : Dobkeratops (le boss emblématique de R-Type)
  - Objectif : 15 kills pour déclencher le boss
- **Mécaniques** : Ennemis basiques et zigzag, introduction du système de Force

#### Niveau 2 : Advanced Combat Zone
- **Thème** : Zone de combat avancée
- **Background** : `assets/textures/back2.jpeg`
- **Musique** : `assets/music/gulag.ogg`
- **Caractéristiques** :
  - Ennemis plus variés (wave, shooter)
  - Boss : Big Ship (vaisseau massif avec attaques multiples)
  - Vitesse de défilement augmentée
- **Mécaniques** : Ennemis tireurs, patterns de mouvement complexes

#### Niveau 3 : Final Battle
- **Thème** : Bataille finale épique
- **Background** : `assets/textures/map.jpg`
- **Musique** : `assets/music/game-background-sound-342336.ogg`
- **Caractéristiques** :
  - Tous les types d'ennemis
  - Boss : Hive Queen (reine finale avec attaques dévastatrices)
  - Difficulté maximale
- **Mécaniques** : Combinaison de tous les patterns, boss multi-phases

#### Système de Progression de Niveau

Le système gère automatiquement :
- **Transition entre niveaux** : Changement de background, musique, et reset des compteurs
- **Progression basée sur les kills** : Chaque niveau a des objectifs spécifiques
- **Gestion des ennemis** : Nettoyage automatique lors du changement de niveau

**Code de référence** :
```cpp
void advanceToNextLevel() {
    _currentLevel++;
    // Changement de background selon le niveau
    // Changement de musique
    // Reset des compteurs et timers
}
```

**Fichiers clés** :
- `engine/include/LevelConfig.hpp` : Structure de configuration de niveau
- `assets/levels/level1.json` : Exemple de configuration JSON

---

### 3 Boss Légendaires

Le jeu implémente 3 boss emblématiques de R-Type, chacun avec des mécaniques de combat uniques et des phases d'attaque variées.

#### 1. Dobkeratops (Niveau 1)
- **Type** : `BossType::DOBKERATOPS`
- **Santé** : 20 HP (ajustable selon la difficulté)
- **Phases** : 3 phases basées sur la santé restante
- **Patterns d'attaque** :
  - **Phase 1** (100-66% HP) : Missile Barrage, Laser Sweep
  - **Phase 2** (66-33% HP) : Missile Barrage, Ram Attack, Laser Sweep
  - **Phase 3** (33-0% HP) : Ram Attack, Missile Barrage, Laser Sweep, Final Rage
- **Mécaniques spéciales** :
  - Mouvement oscillatoire qui s'intensifie avec la perte de santé
  - Attaques de plus en plus rapides dans les phases avancées
  - Ram Attack : Charge vers le joueur avec vitesse variable

#### 2. Big Ship (Niveau 2)
- **Type** : `BossType::BIG_SHIP`
- **Santé** : 50 HP
- **Caractéristiques** :
  - Vaisseau massif avec plusieurs points d'attaque
  - Barrages de missiles multiples
  - Balayages laser larges
  - Attaques de charge (ram)
- **Mécaniques** : Combine plusieurs patterns simultanément

#### 3. Hive Queen (Niveau 3)
- **Type** : `BossType::HIVE_QUEEN`
- **Santé** : 100 HP
- **Caractéristiques** :
  - Boss final avec toutes les capacités
  - Attaques les plus dévastatrices
  - Patterns complexes et imprévisibles
- **Mécaniques** : Phase finale avec attaque "Final Rage"

#### Système de Boss Multi-Phases

Chaque boss suit un système de phases dynamique :

**Gestion des Phases** :
```cpp
void Boss::updateHealthPercent(float currentHP, float maxHP) {
    currentHealthPercent = currentHP / maxHP;
    
    BossPhase newPhase = BossPhase::PHASE_1;
    if (currentHealthPercent <= 0.33f) {
        newPhase = BossPhase::PHASE_3;
    } else if (currentHealthPercent <= 0.66f) {
        newPhase = BossPhase::PHASE_2;
    }
    // Transition de phase avec changement d'attaques
}
```

**Patterns d'Attaque** :
- **MISSILE_BARRAGE** : Lance une série de missiles
- **LASER_SWEEP** : Balaye l'écran avec un laser
- **RAM_ATTACK** : Charge vers le joueur
- **FINAL_RAGE** : Attaque finale dévastatrice

**Fichiers clés** :
- `engine/include/ecs/components/Boss.hpp` : Définition complète du système de boss
- `engine/src/ecs/systems/BossSystem.cpp` : Logique d'exécution des attaques

---

### 3 Armes et Système de Combat

Le jeu implémente un système d'armes varié, avec le système **Force** comme élément central, fidèle à l'esprit du R-Type original.

#### 1. Arme de Base (Normal Bullets)
- **Type** : Projectiles standards
- **Caractéristiques** :
  - Vitesse : 600.0f pixels/seconde
  - Dégâts : 1 point par projectile
  - Cadence : Continue (tir automatique)
- **Utilisation** : Arme principale du joueur
- **Contrôle** : Espace ou clic gauche

#### 2. Force Pod System (Système Emblématique)
Le système Force est l'arme la plus emblématique de R-Type, implémentée avec toutes ses fonctionnalités :

**Attachement Avant/Arrière** :
- **Attaché devant** : Le pod tire vers l'avant avec le joueur
- **Attaché derrière** : Le pod tire vers l'arrière (protection et attaque bidirectionnelle)
- **Contrôle** : Touche `B` pour basculer entre avant/arrière

**Détachement et Indépendance** :
- **Détaché** : Le pod se déplace indépendamment
- **Contrôle** : Touche `D` pour détacher/rappeler
- **Mécanique** : Le pod peut être utilisé comme bouclier mobile ou attaque indépendante

**Protection contre les Missiles** :
- Le pod bloque les projectiles ennemis lorsqu'il est attaché
- Crée une zone de protection autour du joueur

**Super-Charged Missiles** :
- **Système de charge** : Le pod accumule de l'énergie lorsqu'il est attaché
- **Tir chargé** : `Ctrl` ou `Shift` pour tirer un missile super-chargé
- **Coût** : Consomme la charge accumulée (minimum 50% requis)
- **Dégâts** : Dégâts augmentés par rapport aux projectiles normaux

**Animation et Feedback** :
- Animation fluide lors de l'attachement/détachement
- Indicateur visuel de charge dans le HUD
- Sons distincts pour chaque action

**Code de référence** :
```cpp
void updateForcePodFollow(float deltaTime) {
    if (_forcePodDetached) {
        // Le pod se déplace indépendamment
        return;
    }
    
    // Calcul de la position selon l'attachement avant/arrière
    float targetX = _forcePodAttachedFront ? 
        playerTransform->x + 48.0f : 
        playerTransform->x - 48.0f;
}
```

#### 3. Armes Spéciales et Power-ups
- **Force Pod** : Power-up qui active le système Force
- **Speed Boost** : Augmente temporairement la vitesse du joueur
- **Health Pack** : Restaure la santé du joueur

#### Système de Combat Complet

**Gestion des Projectiles** :
- Projectiles joueur et ennemis gérés séparément
- Système de collision précis
- Effets visuels (explosions, particules)

**Fichiers clés** :
- `client/src/main.cpp` : Logique complète du système Force (lignes 455-798)
- `engine/include/ecs/components/HUD.cpp` : Affichage de l'état du Force

---

### 3 Règles de Gameplay Configurables

Le jeu offre un système complet de règles de gameplay configurables, permettant aux joueurs de personnaliser leur expérience.

#### 1. Système de Difficulté (3 Niveaux)

**Easy (Facile)** :
- Multiplicateur santé ennemis : 0.8x (ennemis plus fragiles)
- Multiplicateur vitesse ennemis : 0.8x (ennemis plus lents)
- Multiplicateur spawn rate : 0.8x (moins d'ennemis)
- Multiplicateur dégâts joueur : 1.2x (joueur plus fort)
- Multiplicateur dégâts ennemis : 0.8x (ennemis moins dangereux)

**Normal (Normal)** :
- Tous les multiplicateurs à 1.0x (équilibre par défaut)

**Hard (Difficile)** :
- Multiplicateur santé ennemis : 1.5x (ennemis plus résistants)
- Multiplicateur vitesse ennemis : 1.2x (ennemis plus rapides)
- Multiplicateur spawn rate : 1.3x (plus d'ennemis)
- Multiplicateur dégâts joueur : 0.8x (joueur moins puissant)
- Multiplicateur dégâts ennemis : 1.3x (ennemis plus dangereux)

**Implémentation** :
```cpp
struct DifficultySettings {
    float enemyHealthMultiplier;
    float enemySpeedMultiplier;
    float enemySpawnRateMultiplier;
    float playerDamageMultiplier;
    float enemyDamageMultiplier;
};
```

#### 2. Modes de Jeu (4 Modes)

**Single Player** :
- Mode solo classique
- Progression à travers les 3 niveaux

**Co-op (Coopération)** :
- Mode multijoueur coopératif
- Plusieurs joueurs contre les ennemis

**Versus** :
- Mode compétitif
- Matchs de 60 secondes
- Système de score compétitif

**PVP (Player vs Player)** :
- Combat direct entre joueurs
- Mode arène

**Implémentation** :
```cpp
enum class GameMode {
    SINGLE_PLAYER,
    COOP,
    VERSUS,
    PVP
};
```

#### 3. Règles Avancées

**Friendly Fire** :
- Option pour activer/désactiver les dégâts entre alliés
- Utile en mode coop pour ajuster la difficulté

**Bonuses Enabled** :
- Active/désactive l'apparition des power-ups
- Permet de créer des modes de jeu "hardcore"

**Configuration** :
```cpp
struct GameplayRules {
    DifficultyLevel difficulty;
    GameMode gameMode;
    bool friendlyFire;
    bool bonusesEnabled;
};
```

**Interface Utilisateur** :
- Menu des paramètres complet
- Changement en temps réel
- Sauvegarde des préférences

**Fichiers clés** :
- `engine/include/GameplayRules.hpp` : Définition complète du système
- `client/src/SettingsMenu.cpp` : Interface de configuration

---

### 3 Éléments de Sound Design

Le jeu implémente un système audio complet avec musique contextuelle, effets sonores et gestion avancée du volume.

#### 1. Système de Musique Contextuelle

Le système de musique s'adapte automatiquement au contexte du jeu :

**Contextes Musicaux** :
- **MENU** : Musique pour les menus principaux
- **SETTINGS** : Musique pour le menu des paramètres
- **COMBAT** : Musique de combat avec playlist et shuffle
- **BOSS** : Musique épique pour les combats de boss
- **GAME_OVER** : Musique de fin de partie
- **VICTORY** : Musique de victoire

**Fonctionnalités Avancées** :
- **Playlist de Combat** : Plusieurs pistes pour le combat avec shuffle optionnel
- **Transitions Fluides** : Fade in/out entre les pistes
- **Assignation Personnalisée** : Les joueurs peuvent assigner leurs pistes préférées à chaque contexte
- **Sauvegarde des Préférences** : Les choix musicaux sont sauvegardés

**Configuration JSON** :
```json
{
  "tracks": [
    {
      "id": "combat_track_1",
      "title": "Intense Battle",
      "filepath": "assets/music/combat1.ogg",
      "contexts": ["COMBAT"],
      "defaultVolume": 0.6
    }
  ]
}
```

#### 2. Effets Sonores (SFX)

**Types d'Effets Sonores** :
- **Tir** : Son des projectiles
- **Explosion** : Sons d'explosion variés
- **Force Attach/Detach** : Sons pour les actions du Force pod
- **Level Transition** : Son de transition entre niveaux
- **UI Sounds** : Sons pour les interactions d'interface

**Gestion Avancée** :
- Pool de sons pour éviter les allocations répétées
- Volume indépendant pour les SFX
- Priorisation des sons importants

#### 3. Gestion du Volume Multi-Niveaux

**3 Niveaux de Volume** :
- **Master Volume** : Volume général (affecte tout)
- **Music Volume** : Volume de la musique uniquement
- **SFX Volume** : Volume des effets sonores uniquement

**Interface** :
- Contrôles dans le menu des paramètres
- Ajustement en temps réel
- Sauvegarde automatique des préférences

**Implémentation** :
```cpp
void setVolumeSettings(float masterVolume, float musicVolume, float sfxVolume) {
    _masterVolume = masterVolume;
    _musicVolume = musicVolume;
    _sfxVolume = sfxVolume;
    // Application immédiate
}
```

**Fichiers clés** :
- `client/include/MusicManager.hpp` : Gestionnaire de musique contextuelle
- `client/src/MusicManager.cpp` : Implémentation complète
- `client/include/AudioManager.hpp` : Gestionnaire audio de base
- `assets/music/music_config.json` : Configuration des pistes musicales

---

## Outils de Création de Contenu pour les Game Designers

### Architecture d'Extensibilité Runtime

Le moteur de jeu a été conçu avec l'extensibilité en tête, permettant aux game designers d'ajouter du contenu sans modifier le code C++.

#### Principes de Conception

**1. Séparation Données/Code** :
- Tous les contenus sont définis dans des fichiers externes (JSON, Lua)
- Le code C++ charge et interprète ces fichiers à l'exécution
- Aucune recompilation nécessaire pour ajouter du contenu

**2. Système de Plugins** :
- Architecture modulaire permettant l'ajout de fonctionnalités
- Chargement dynamique de comportements
- APIs bien définies pour l'extension

**3. Hot Reload** :
- Rechargement des configurations sans redémarrer le jeu
- Test immédiat des modifications
- Itération rapide pour les designers

#### Architecture Modulaire

```
Game Engine
├── Core ECS (Entity-Component-System)
├── Content Loaders
│   ├── JSON Config Loader
│   ├── Lua Script Loader
│   └── Resource Manager
├── Content Editors
│   ├── Level Editor
│   ├── GUI Editor
│   └── Enemy Editor
└── Runtime Systems
    ├── Enemy Spawner
    ├── Boss Manager
    └── Weapon System
```

---

### Formats Standards et Configuration JSON

Tous les contenus de jeu sont définis dans des fichiers JSON standardisés, faciles à modifier sans connaissances en programmation.

#### Format de Niveau (LevelConfig)

**Structure JSON** :
```json
{
  "name": "Space Corridor",
  "backgroundTexture": "assets/textures/back1.jpg",
  "backgroundMusic": "assets/music/track.ogg",
  "duration": 120.0,
  "enemies": [
    {
      "type": "zigzag",
      "spawnTime": 15.0,
      "position": [800, 150],
      "velocity": [-80, 0],
      "health": 2,
      "movementPattern": "zigzag"
    }
  ],
  "powerUps": [
    {
      "type": "force",
      "spawnTime": 30.0,
      "position": [400, 200]
    }
  ],
  "boss": {
    "type": "dobkeratops",
    "spawnTime": 100.0,
    "position": [700, 200],
    "health": 50,
    "attackPatterns": ["straight_shot", "spread_shot", "charge"]
  }
}
```

**Avantages** :
- Format lisible et éditable par des non-programmeurs
- Validation possible avec des schémas JSON
- Versioning facile avec Git
- Modification sans recompilation

#### Format de Configuration GUI

**Structure JSON** :
```json
{
  "menus": [
    {
      "id": "main_menu",
      "elements": [
        {
          "id": "play_button",
          "type": "button",
          "text": "PLAY",
          "position": [400, 300],
          "size": [200, 50],
          "callback": "startGame"
        }
      ]
    }
  ]
}
```

#### Format de Configuration Musicale

**Structure JSON** :
```json
{
  "tracks": [
    {
      "id": "combat_1",
      "title": "Intense Battle",
      "filepath": "assets/music/combat1.ogg",
      "contexts": ["COMBAT", "BOSS"],
      "defaultVolume": 0.6
    }
  ],
  "assignments": {
    "COMBAT": "combat_1",
    "BOSS": "boss_theme_1"
  }
}
```

**Fichiers clés** :
- `engine/include/LevelConfig.hpp` : Structure de niveau
- `engine/src/GUIConfig.cpp` : Chargement des configurations GUI
- `assets/levels/level1.json` : Exemple de niveau

---

### Système de Scripting Lua

Le moteur intègre un système de scripting Lua complet, permettant aux game designers de programmer des comportements sans toucher au code C++.

#### Fonctionnalités Lua

**1. Contrôle GUI** :
```lua
-- Afficher/masquer des menus
showMenu("main_menu")
hideMenu("settings_menu")

-- Modifier des éléments
setElementText("score_label", "Score: 1000")
setElementVisible("boss_health_bar", true)
setElementPosition("player_hud", 10, 10)
```

**2. Contrôle du Jeu** :
```lua
-- Actions de jeu
startGame()
pauseGame()
resumeGame()
exitGame()
openSettings()
```

**3. Audio** :
```lua
-- Contrôle audio
playSound("explosion")
playMusic("boss_theme")
stopMusic()
```

**4. Input** :
```lua
-- Détection d'input
if isKeyPressed("SPACE") then
    fireBullet()
end

local mouseX = getMouseX()
local mouseY = getMouseY()
```

**5. Animations** :
```lua
-- Animations d'éléments
fadeInElement("menu_panel", 1.0)
fadeOutElement("old_menu", 0.5)
slideElement("button", 400, 300, 0.3)
```

#### Exemple de Script Lua Complet

```lua
-- Script de boss battle
function onBossSpawn()
    -- Afficher le HUD du boss
    setElementVisible("boss_health_bar", true)
    setElementText("boss_name_label", "Dobkeratops")
    
    -- Changer la musique
    playMusic("boss_theme")
    
    -- Animation d'entrée
    fadeInElement("boss_intro_panel", 2.0)
end

function onBossDefeated()
    -- Cacher le HUD
    setElementVisible("boss_health_bar", false)
    
    -- Animation de victoire
    fadeInElement("victory_panel", 1.0)
    playSound("boss_defeated")
    
    -- Transition vers le niveau suivant
    wait(3.0)
    advanceLevel()
end
```

#### Intégration C++

**Enregistrement des Fonctions Lua** :
```cpp
void LuaGUIScriptManager::registerLuaFunctions() {
    lua_register(_luaState, "showMenu", lua_showMenu);
    lua_register(_luaState, "hideMenu", lua_hideMenu);
    lua_register(_luaState, "setElementText", lua_setElementText);
    // ... autres fonctions
}
```

**Avantages pour les Designers** :
- Pas besoin de connaître le C++
- Syntaxe simple et intuitive
- Test immédiat des scripts
- Documentation complète fournie

**Fichiers clés** :
- `engine/include/LuaGUIScriptManager.hpp` : Interface du système Lua
- `engine/src/LuaGUIScriptManager.cpp` : Implémentation
- `docs/graphics.md` : Documentation complète du scripting Lua

---

### Éditeurs de Contenu

Le projet fournit des éditeurs visuels intégrés pour créer et modifier facilement le contenu du jeu.

#### 1. Level Editor (Éditeur de Niveaux)

**Fonctionnalités** :
- Placement visuel d'ennemis sur une timeline
- Configuration de power-ups
- Définition des boss
- Prévisualisation en temps réel
- Sauvegarde/Chargement de niveaux

**Contrôles** :
- `E` : Mode placement ennemi
- `P` : Mode placement power-up
- `B` : Configuration boss
- `S` : Sauvegarder niveau
- `L` : Charger niveau
- `N` : Nouveau niveau
- `Clic gauche` : Placer élément
- `Clic droit` : Supprimer élément

**Interface** :
- Timeline horizontale pour naviguer dans le temps
- Vue d'édition avec grille
- Panneau de propriétés pour configurer les éléments
- Prévisualisation du niveau

**Exemple d'utilisation** :
```cpp
// Ajouter un ennemi
levelEditor.addEnemySpawn("zigzag", 15.0f, sf::Vector2f(800, 150));

// Configurer un boss
levelEditor.setBossConfig("dobkeratops", 100.0f, 50);

// Sauvegarder
levelEditor.saveLevel("assets/levels/my_level.json");
```

**Fichiers clés** :
- `gui/include/LevelEditor.hpp` : Interface de l'éditeur
- `gui/src/LevelEditor.cpp` : Implémentation
- `client/src/TutorialMenu.cpp` : Intégration dans le jeu

#### 2. GUI Editor (Éditeur d'Interface)

**Fonctionnalités** :
- Création d'interfaces par drag-and-drop
- Édition des propriétés visuelles
- Test des interactions
- Export en JSON

**Workflow** :
1. Créer un nouveau menu ou ouvrir un existant
2. Ajouter des éléments (boutons, labels, panels)
3. Configurer les propriétés (position, taille, couleur, texte)
4. Ajouter des callbacks Lua
5. Prévisualiser et tester
6. Exporter en JSON

**Fichiers clés** :
- `engine/include/DynamicGUIManager.hpp` : Gestionnaire GUI
- `docs/graphics.md` : Guide complet de l'éditeur GUI

#### 3. Enemy Editor (Éditeur d'Ennemis) - Conceptuel

Bien que non encore implémenté, l'architecture permet facilement d'ajouter un éditeur d'ennemis qui permettrait de :
- Définir de nouveaux types d'ennemis
- Configurer les patterns de mouvement
- Définir les statistiques (santé, vitesse, dégâts)
- Tester les comportements

---

### APIs et Documentation

#### APIs Principales pour les Game Designers

**1. API de Niveau** :
```cpp
// Charger un niveau depuis JSON
auto level = LevelConfig::loadFromFile("assets/levels/level1.json");

// Créer un niveau programmatiquement
LevelConfig level;
level.name = "My Level";
level.backgroundTexture = "assets/textures/bg.jpg";
level.enemies.push_back({...});
level.saveToFile("assets/levels/my_level.json");
```

**2. API GUI** :
```cpp
// Charger une configuration GUI
guiManager.loadGUIConfig("assets/gui/main_menu.json");

// Modifier dynamiquement
guiManager.showMenu("main_menu");
guiManager.setElementText("score_label", "1000");
guiManager.addElement("main_menu", buttonConfig);
```

**3. API Audio** :
```cpp
// Charger la configuration musicale
musicManager.loadConfiguration("assets/music/music_config.json");

// Assigner une piste à un contexte
musicManager.assignTrackToContext("combat_1", MusicContext::COMBAT);

// Changer de contexte
musicManager.setContext(MusicContext::BOSS);
musicManager.playContextMusic();
```

**4. API ECS (Pour comportements avancés)** :
```cpp
// Créer une entité
EntityId enemy = registry.createEntity();

// Ajouter des composants
registry.addComponent<Transform>(enemy, Transform{800, 300, ...});
registry.addComponent<Enemy>(enemy, Enemy{0, EnemyType::ZIGZAG, ...});
registry.addComponent<Sprite>(enemy, sprite);
```

#### Documentation Complète

**Guides Disponibles** :
1. **docs/graphics.md** : Guide complet du système GUI et des éditeurs
2. **docs/R-TYPE_ENGINE_DOCUMENTATION.md** : Documentation technique du moteur ECS
3. **docs/ADVANCED_GAMEPLAY_TRACK3.md** : Cette documentation

**Tutoriels** :
- Comment créer un nouveau niveau
- Comment ajouter un nouvel ennemi
- Comment créer une interface GUI
- Comment écrire des scripts Lua
- Comment configurer la musique

**Exemples** :
- `assets/levels/level1.json` : Exemple de niveau complet
- `assets/music/music_config.json` : Exemple de configuration musicale
- `assets/gui/` : Exemples de configurations GUI

---

## Conclusion

Le projet R-Type répond complètement aux exigences de la **Track #3: Advanced Gameplay** en offrant :

### Pour les Joueurs

✅ **3+ Monstres** avec patterns de mouvement variés (Basic, Zigzag, Wave, Shooter, Big)  
✅ **3 Niveaux** complets avec thèmes et mécaniques uniques  
✅ **3 Boss** légendaires (Dobkeratops, Big Ship, Hive Queen) avec systèmes multi-phases  
✅ **3 Armes** : Projectiles normaux, Système Force complet, Missiles super-chargés  
✅ **3+ Règles de Gameplay** : Difficulté (3 niveaux), Modes de jeu (4 modes), Friendly Fire, Bonuses  
✅ **3 Éléments de Sound Design** : Musique contextuelle, Effets sonores, Gestion multi-niveaux du volume  

### Pour les Game Designers

✅ **Architecture Extensible** : Séparation données/code, système modulaire  
✅ **Formats Standards** : JSON pour tous les contenus (niveaux, GUI, musique)  
✅ **Scripting Lua** : Système complet pour programmer des comportements  
✅ **Éditeurs Visuels** : Level Editor et GUI Editor intégrés  
✅ **APIs Bien Définies** : Interfaces claires pour l'extension  
✅ **Documentation Complète** : Guides, tutoriels, exemples  

### Points Forts du Système

1. **Réutilisabilité** : Les systèmes sont conçus pour être facilement réutilisables
2. **Extensibilité** : Ajout de contenu sans modification du code C++
3. **Accessibilité** : Les game designers n'ont pas besoin de connaître le C++
4. **Itération Rapide** : Test immédiat des modifications
5. **Qualité** : Systèmes robustes et bien testés

Le projet démontre qu'il est possible d'avoir à la fois un gameplay riche et varié pour les joueurs, ET des outils puissants et accessibles pour les game designers, répondant ainsi parfaitement aux objectifs de la track #3.

---

**Documentation créée le** : 2024  
**Version du projet** : R-Type ECS Engine v1.0  
**Auteur** : Équipe R-Type

