# Gestionnaire de Notes Étudiant 🎓

Un utilitaire en C pour classer les étudiants par mérite et gérer les résultats académiques.

## 📝 Description
Ce logiciel permet de :
- Organiser une liste d'étudiants par **ordre alphabétique**.
- Trier les records par **ordre de mérite** (Note : Max -> Min) ou inversement.
- Ajouter de nouveaux étudiants avec **validation de la note** (0-20).
- Générer un **feedback automatique** : Admis (≥ 10) ou Ajourné (< 10).

## 🧠 Algorithmes & Logique
- **Tri à bulles (Bubble Sort)** : Algorithme utilisé pour les classements.
- **Pointeurs** : Utilisation de pointeurs pour modifier les données en mémoire.
- **Logique Métier** : Calcul de décision automatisé pour les feedbacks.

## 🚀 Lancement
```bash
gcc main.c -o grades
./grades
```

---
*Projet #3 du défi "Un Projet par Jour"*
Créer par ADJIGNON Crédo