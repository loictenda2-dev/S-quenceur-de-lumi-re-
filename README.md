🎄 Sequenceur de lumiere – Projet 45
📌 Description

Light Sequencer est une application graphique développée en C++ avec SDL3 et ImGui.
Elle permet de créer et visualiser des séquences de lumières animées, représentées par des cercles colorés qui s’activent selon un rythme donné.

Le projet a pour objectif de simuler un séquenceur lumineux, comme ceux utilisés pour les décorations (ex : Noël), les jeux de lumière ou des installations visuelles simples.

🎯 Objectifs du projet

Créer une interface graphique interactive

Manipuler des éléments visuels animés

Comprendre la gestion du temps, du rythme (BPM) et des animations

Mettre en pratique la programmation C++ orientée projet

🖥️ Fonctionnalités actuelles

✔ Interface graphique avec SDL3 + ImGui
✔ Ajout de lumières par clic dans une zone dédiée
✔ Représentation des lumières sous forme de cercles
✔ Sélection d’une lumière par clic
✔ Activation / désactivation des lumières
✔ Séquence rythmée basée sur un BPM global
✔ Animation visuelle de la lumière active
✔ Fond graphique simple (statique ou légèrement animé selon la version)
✔ Navigation entre différentes pages (Accueil / Séquenceur / Paramètres basiques)

🧭 Organisation de l’application
Pages principales

Accueil

Présentation du projet

Bouton pour accéder au séquenceur

Séquenceur

Zone de création des lumières

Affichage des cercles lumineux

Contrôles de base (lecture / arrêt, BPM)

Sélection et suppression de lumières

Paramètres

Prévu pour centraliser les réglages (en cours d’évolution)

🛠️ Technologies utilisées

Langage : C++

Bibliothèques :

SDL3 (fenêtre, rendu, événements)

ImGui (interface utilisateur)

Compilation : g++

⚙️ Compilation

Exemple de commande de compilation sous Windows (MinGW) :

g++ main.cpp LightSequencer.cpp imgui/imgui.cpp \
imgui/imgui_draw.cpp imgui/imgui_tables.cpp imgui/imgui_widgets.cpp \
imgui/backends/imgui_impl_sdl3.cpp imgui/backends/imgui_impl_sdlrenderer3.cpp \
-Iimgui -Iimgui/backends -lSDL3 -o light_sequencer

▶️ Exécution

Après compilation :

./light_sequencer

📁 Structure du projet
src/
│── main.cpp              # Interface graphique et logique principale
│── LightSequencer.h      # Définition du séquenceur
│── LightSequencer.cpp    # Logique des lumières
│
├── imgui/
│   ├── imgui.cpp
│   ├── imgui_draw.cpp
│   ├── imgui_tables.cpp
│   ├── imgui_widgets.cpp
│   └── backends/
│       ├── imgui_impl_sdl3.cpp
│       └── imgui_impl_sdlrenderer3.cpp

🚧 Limitations actuelles

Pas encore de sauvegarde des séquences

Pas de synchronisation audio

Paramètres avancés encore en développement

Application orientée visualisation, pas contrôle matériel réel

🔮 Améliorations possibles

Ajout d’un vrai panneau de paramètres complet

Gestion de plusieurs types d’animations

Sauvegarde / chargement de séquences

Synchronisation avec musique

Amélioration des effets visuels

👤 Auteur

Projet réalisé par Loïc Tenda
Dans le cadre du Projet 45:sequenceur de lumiere
