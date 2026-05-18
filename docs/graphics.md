# **R-TYPE GUI System - Designer's Guide**

## **Table des Matières**

1. [Introduction](#introduction)
2. [Architecture du Système GUI](#architecture)
3. [Configuration JSON](#configuration-json)
4. [Scripting Lua](#scripting-lua)
5. [Éditeur GUI Visuel](#editeur-gui-visuel)
6. [Level Editor](#level-editor)
7. [HUD et Force Weapon](#hud-et-force-weapon)
8. [Exemples Pratiques](#exemples-pratiques)
9. [Troubleshooting](#troubleshooting)
10. [API Reference](#api-reference)

---

## **Introduction**

Le système GUI de R-TYPE a été conçu selon les principes des **Game Designers: content creation tools** pour permettre aux designers de créer et modifier facilement les interfaces utilisateur sans avoir besoin de programmer en C++.

### **Principes Clés :**
- **Données externes** : Tous les GUI sont définis dans des fichiers JSON
- **Scripting Lua** : Logique GUI programmable sans recompilation
- **Éditeur visuel** : Interface drag-and-drop pour créer des GUI
- **Runtime extensible** : Ajout de contenu sans redémarrage
- **Documentation complète** : Guides étape par étape

### **Avantages pour les Designers :**
- **Pas de C++ requis** : Créez des GUI avec JSON et Lua
- **Modification en temps réel** : Testez vos changements instantanément
- **Outils dédiés** : Éditeurs visuels pour tous les éléments
- **Documentation complète** : Guides et exemples pour tout

---

## **Architecture du Système GUI**

### **Composants Principaux :**

```
GUI System
├── GUIConfig (Configuration JSON)
├── DynamicGUIManager (Gestionnaire principal)
├── LuaGUIScriptManager (Scripting Lua)
├── VisualGUIEditor (Éditeur visuel)
├── LevelEditor (Éditeur de niveaux)
└── HUD System (Interface de jeu)
```

### **Flux de Travail :**

1. **Design** → Utilisez l'éditeur visuel ou créez des fichiers JSON
2. **Script** → Ajoutez la logique avec Lua
3. **Test** → Prévisualisez dans l'éditeur
4. **Intégration** → Le jeu charge automatiquement vos GUI

---

## **Configuration JSON**

### **Structure de Base :**

```json
{
  "version": "1.0",
  "theme": {
    "name": "rtype_default",
    "primaryColor": "#4682B4",
    "secondaryColor": "#6495ED",
    "accentColor": "#FFD700",
    "textColor": "#FFFFFF",
    "fontFamily": "Breaking Road.ttf",
    "defaultFontSize": 24
  },
  "menus": [
    {
      "id": "main_menu",
      "name": "Main Menu",
      "backgroundTexture": "assets/textures/menu_background.png",
      "elements": [
        {
          "id": "play_button",
          "type": "button",
          "position": [412, 300],
          "size": [200, 60],
          "text": "PLAY",
          "backgroundColor": "#4682B4",
          "hoverColor": "#6495ED",
          "textColor": "#FFFFFF"
        }
      ]
    }
  ]
}
```

### **Types d'Éléments Disponibles :**

| Type | Description | Propriétés |
|------|-------------|------------|
| `button` | Bouton cliquable | text, backgroundColor, hoverColor |
| `label` | Texte statique | text, textColor, fontSize |
| `panel` | Conteneur | backgroundColor, size |
| `image` | Image | texture, size |
| `progress_bar` | Barre de progression | currentValue, maxValue |
| `slider` | Curseur | minValue, maxValue, defaultValue |

### **Propriétés Communes :**

```json
{
  "id": "element_id",           // Identifiant unique
  "type": "button",             // Type d'élément
  "position": [100, 200],       // Position (x, y)
  "size": [200, 60],           // Taille (width, height)
  "visible": true,             // Visibilité
  "enabled": true,             // État actif
  "scriptFile": "script.lua"    // Script Lua associé
}
```

---

## **Scripting Lua**

### **Fonctions Disponibles :**

#### **Gestion des Menus :**
```lua
showMenu("menu_id")           -- Afficher un menu
hideMenu("menu_id")          -- Masquer un menu
```

#### **Gestion des Éléments :**
```lua
setElementText("element_id", "Nouveau texte")
setElementVisible("element_id", true)
setElementEnabled("element_id", false)
setElementPosition("element_id", 100, 200)
setElementSize("element_id", 200, 60)
setElementColor("element_id", 1.0, 0.0, 0.0, 1.0)  -- RGBA
```

#### **Contrôle du Jeu :**
```lua
startGame()                  -- Démarrer le jeu
pauseGame()                  -- Mettre en pause
resumeGame()                 -- Reprendre
exitGame()                   -- Quitter
openSettings()               -- Ouvrir les paramètres
```

#### **Audio :**
```lua
playSound("path/to/sound.wav")
playMusic("path/to/music.ogg")
stopMusic()
```

#### **Animations :**
```lua
animateElement("element_id", "fadeIn", 1.0)
fadeInElement("element_id", 0.5)
fadeOutElement("element_id", 0.5)
slideElement("element_id", 200, 300, 1.0)
```

### **Exemple de Script Complet :**

```lua
-- Menu principal
function initMainMenu()
    -- Configuration initiale
    setElementColor("play_button", 0.27, 0.51, 0.71, 1.0)
    
    -- Enregistrer les callbacks
    registerCallback("onPlayClicked", onPlayClicked)
end

function onPlayClicked()
    -- Animation du bouton
    animateElement("play_button", "press", 0.1)
    
    -- Son
    playSound("assets/music/bullet_shot.wav")
    
    -- Démarrer le jeu
    startGame()
end

-- Initialiser le menu
initMainMenu()
```

---

## **Éditeur GUI Visuel**

### **Utilisation de l'Éditeur :**

1. **Lancer l'éditeur :**
   ```bash
   ./gui_editor
   ```

2. **Interface de l'éditeur :**
   - **Toolbar** : Outils de création
   - **Canvas** : Zone de design
   - **Properties Panel** : Propriétés des éléments
   - **Element List** : Liste des éléments

3. **Créer un nouveau menu :**
   - Cliquez sur "New Menu"
   - Entrez l'ID du menu
   - Configurez les propriétés de base

4. **Ajouter des éléments :**
   - Sélectionnez le type d'élément dans la toolbar
   - Cliquez sur le canvas pour le placer
   - Modifiez les propriétés dans le panel

5. **Tester le menu :**
   - Cliquez sur "Preview" pour prévisualiser
   - Cliquez sur "Test" pour tester les interactions

### **Raccourcis Clavier :**

| Touche | Action |
|--------|--------|
| `Ctrl+N` | Nouveau projet |
| `Ctrl+S` | Sauvegarder |
| `Ctrl+O` | Ouvrir projet |
| `Ctrl+Z` | Annuler |
| `Ctrl+Y` | Rétablir |
| `F5` | Prévisualiser |
| `F6` | Tester |
| `Delete` | Supprimer élément sélectionné |
| `Ctrl+D` | Dupliquer élément |

---

## **Level Editor**

### **Utilisation du Level Editor :**

1. **Lancer l'éditeur :**
   ```bash
   ./level_editor
   ```

2. **Contrôles :**
   - `E` : Mode placement ennemi
   - `P` : Mode placement power-up
   - `B` : Configuration boss
   - `S` : Sauvegarder niveau
   - `L` : Charger niveau
   - `N` : Nouveau niveau
   - `Clic gauche` : Placer élément
   - `Clic droit` : Supprimer élément

3. **Timeline :**
   - Barre horizontale en bas
   - Curseur rouge = temps actuel
   - Cliquez pour naviguer dans le temps

### **Types d'Éléments :**

#### **Ennemis :**
```json
{
  "type": "basic",           // Type d'ennemi
  "spawnTime": 10.5,         // Temps d'apparition
  "position": [800, 300],    // Position
  "velocity": [-100, 0],     // Vitesse
  "health": 50,              // Points de vie
  "movementPattern": "straight"  // Pattern de mouvement
}
```

#### **Power-ups :**
```json
{
  "type": "force",           // Type de power-up
  "spawnTime": 15.0,         // Temps d'apparition
  "position": [600, 200]     // Position
}
```

#### **Boss :**
```json
{
  "type": "dobkeratops",     // Type de boss
  "spawnTime": 45.0,         // Temps d'apparition
  "position": [800, 300],    // Position
  "health": 1000,            // Points de vie
  "attackPatterns": ["phase1", "phase2", "phase3"]
}
```

---

## **HUD et Force Weapon**

### **Éléments du HUD :**

Le HUD affiche automatiquement :
- **Score** : Points du joueur
- **Vies** : Nombre de vies restantes
- **Santé** : Barre de vie du joueur
- **Force Weapon** : Indicateur et charge
- **Boss Health** : Barre de vie du boss (si actif)

### **Force Weapon Feedback :**

#### **Indicateur Visuel :**
- **Vert** : Force attachée à l'avant
- **Bleu-vert** : Force attachée à l'arrière
- **Jaune-orange** : Force détachée

#### **Barre de Charge :**
- **Jaune** : Charge faible (0-50%)
- **Orange** : Charge moyenne (50-80%)
- **Rouge** : Charge complète (80-100%)

#### **Effets Visuels :**
- **Pulsation** : Quand la charge est complète
- **Lueur** : Quand la Force est détachée
- **Animation** : Transitions d'état

### **Scripting du HUD :**

```lua
-- Mettre à jour le score
updateScore(1500)

-- Mettre à jour les vies
updateLives(2)

-- Mettre à jour la santé
updateHealth(75)

-- Mettre à jour la Force
updateForceStatus(true, true, 0.8)  -- hasForce, attached, charge

-- Afficher le boss
showBossHealth("Dobkeratops", 800, 1000)

-- Masquer le boss
hideBossHealth()
```

---

## **Exemples Pratiques**

### **Exemple 1 : Menu Principal Personnalisé**

```json
{
  "id": "custom_main_menu",
  "name": "Custom Main Menu",
  "backgroundTexture": "assets/textures/custom_bg.png",
  "elements": [
    {
      "id": "title",
      "type": "label",
      "position": [400, 100],
      "size": [200, 80],
      "text": "MY R-TYPE",
      "textColor": "#FFD700",
      "fontSize": 48
    },
    {
      "id": "play_btn",
      "type": "button",
      "position": [400, 250],
      "size": [200, 60],
      "text": "START MISSION",
      "backgroundColor": "#00FF00",
      "hoverColor": "#00CC00",
      "scriptFile": "scripts/custom_play.lua"
    }
  ]
}
```

### **Exemple 2 : Script de Bouton Personnalisé**

```lua
-- custom_play.lua
function onPlayClicked()
    -- Animation spéciale
    animateElement("play_btn", "rotate", 0.5)
    
    -- Son personnalisé
    playSound("assets/music/custom_start.wav")
    
    -- Effet de transition
    fadeOutElement("title", 1.0)
    
    -- Démarrer le jeu après l'animation
    registerCallback("startAfterAnimation", function()
        startGame()
    end)
end
```

### **Exemple 3 : HUD Personnalisé**

```lua
-- hud_custom.lua
function createCustomHUD()
    -- Ajouter un compteur de munitions
    addElement("ammo_counter", "label")
    setElementPosition("ammo_counter", 50, 100)
    setElementText("ammo_counter", "Ammo: ∞")
    setElementColor("ammo_counter", "#FFFF00")
    
    -- Ajouter un radar
    addElement("radar", "panel")
    setElementPosition("radar", 800, 50)
    setElementSize("radar", 150, 150)
    setElementColor("radar", "#00FF00")
end
```

---

## **Troubleshooting**

### **Problèmes Courants :**

#### **1. GUI ne se charge pas**
- Vérifiez la syntaxe JSON
- Vérifiez les chemins des textures
- Vérifiez les IDs uniques

#### **2. Scripts Lua ne fonctionnent pas**
- Vérifiez la syntaxe Lua
- Vérifiez les noms de fonctions
- Vérifiez les chemins des scripts

#### **3. Éléments ne s'affichent pas**
- Vérifiez la propriété `visible`
- Vérifiez les positions et tailles
- Vérifiez les couleurs (alpha)

#### **4. Animations ne marchent pas**
- Vérifiez les noms d'animations
- Vérifiez les durées
- Vérifiez les callbacks

### **Outils de Debug :**

```lua
-- Activer le mode debug
setDebugMode(true)

-- Afficher les informations d'élément
printElementInfo("element_id")

-- Valider la configuration
validateConfig()
```

---

## **API Reference**

### **Fonctions GUI :**

| Fonction | Paramètres | Description |
|-----------|------------|-------------|
| `showMenu(id)` | string | Affiche un menu |
| `hideMenu(id)` | string | Masque un menu |
| `setElementText(id, text)` | string, string | Change le texte |
| `setElementVisible(id, visible)` | string, bool | Change la visibilité |
| `setElementEnabled(id, enabled)` | string, bool | Change l'état actif |
| `setElementPosition(id, x, y)` | string, float, float | Change la position |
| `setElementSize(id, w, h)` | string, float, float | Change la taille |
| `setElementColor(id, r, g, b, a)` | string, float, float, float, float | Change la couleur |

### **Fonctions de Jeu :**

| Fonction | Paramètres | Description |
|-----------|------------|-------------|
| `startGame()` | - | Démarre le jeu |
| `pauseGame()` | - | Met en pause |
| `resumeGame()` | - | Reprend le jeu |
| `exitGame()` | - | Quitte le jeu |
| `openSettings()` | - | Ouvre les paramètres |

### **Fonctions Audio :**

| Fonction | Paramètres | Description |
|-----------|------------|-------------|
| `playSound(path)` | string | Joue un son |
| `playMusic(path)` | string | Joue une musique |
| `stopMusic()` | - | Arrête la musique |

### **Fonctions d'Animation :**

| Fonction | Paramètres | Description |
|-----------|------------|-------------|
| `animateElement(id, type, duration)` | string, string, float | Anime un élément |
| `fadeInElement(id, duration)` | string, float | Fondu d'entrée |
| `fadeOutElement(id, duration)` | string, float | Fondu de sortie |
| `slideElement(id, x, y, duration)` | string, float, float, float | Glissement |

---

## **Conclusion**

Ce système GUI vous permet de créer des interfaces utilisateur professionnelles pour R-TYPE sans avoir besoin de programmer en C++. Utilisez les outils fournis pour :

1. **Créer** des menus avec l'éditeur visuel
2. **Script** la logique avec Lua
3. **Tester** vos créations en temps réel
4. **Intégrer** facilement dans le jeu

Pour plus d'aide, consultez les exemples dans `/assets/scripts/` et les fichiers de configuration dans `/assets/gui/`.

**Bon design !**
