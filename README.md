# RealisticPiano – VST3 (JUCE)

[![Built with LN‑AI](https://img.shields.io/badge/Built%20with-LN--AI-8A2BE2?style=for-the-badge)](https://plugin-mao.fr/LN-AI/)  
[![JUCE](https://img.shields.io/badge/JUCE-Framework-2A73CC?style=for-the-badge)](https://juce.com/)

Un instrument virtuel de piano, au format VST3, avec clavier intégré et contrôles d’enveloppe (ADSR), marteau et volume.

## Démo

[![Aperçu vidéo](Capture.png)](video.mp4)  
• Cliquez l’image pour lire la vidéo locale: [video.mp4](video.mp4)

## Captures d’écran

![Interface du plugin](Capture.png)

![Interface – autre vue](Capture%202.png)

## Créé sans écrire une seule ligne de code – grâce à LN‑AI

Ce plugin a été conçu et généré avec l’application LN‑AI pour Windows, sans taper une seule ligne de code à la main.  
LN‑AI permet de piloter des modèles IA (cloud ou locaux via Ollama) pour créer des projets complets : code, arborescence, et fichiers prêts à l’emploi.

En savoir plus : https://plugin-mao.fr/LN-AI/

## Installation (Windows)

- Copiez le fichier VST3 compilé dans le dossier standard :
  - `vst3/RealisticPiano.vst3` → `C:\Program Files\Common Files\VST3`
- Ouvrez votre DAW (FL Studio, Ableton Live, Reaper, etc.), rescannez les plugins, puis chargez « RealisticPiano ».

## Utilisation

- Clavier intégré pour tester sans clavier MIDI externe.
- Contrôles :
  - Attack, Decay, Sustain, Release : forme de l’enveloppe (ADSR).
  - Hammer : intensité de l’attaque simulant le marteau.
  - Volume : gain de sortie.

## Compilation depuis les sources

- Prérequis : JUCE (v6/v7) et Projucer installés sur Windows.
- Ouvrez le projet : `RealisticPiano.jucer` dans Projucer.
- Exportez vers votre IDE (Visual Studio 2022, MinGW, etc.) depuis Projucer.
- Compilez la cible VST3, puis déployez le binaire dans `C:\Program Files\Common Files\VST3`.

## Détails techniques

- Synthèse par voix avec enveloppe ADSR, harmoniques simples et « hammer strike » (bruit transitoire).
- 16 voix de polyphonie, clavier MIDI à l’écran.
- Paramètres exposés : attack, decay, sustain, release, hammer, gain.

## Remerciements

- LN‑AI – Assistant IA de développement Windows : https://plugin-mao.fr/LN-AI/
- JUCE – Framework audio C++ : https://juce.com/

